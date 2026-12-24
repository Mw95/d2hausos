#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\INVENTORY\\Inventory.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../UNITS/UnitsLocal.h"
#include "../DATATBLS/DataTbls.h"

#define INVPAGE_NONE		255

#define INVGRID_BODY		0
#define INVGRID_BELT		1
#define INVGRID_PAGES		2

#define INVCATEGORY_NONE	0
#define INVCATEGORY_PAGE	1
#define INVCATEGORY_BELT	2
#define INVCATEGORY_BODY	3
#define INVCATEGORY_SWAPBODY	4

#define NUM_BODYLOCS		13
#define NUM_WORN_BODYLOCS	11
#define NUM_BELT_SLOTS		16

struct INVFREECHAINB
{
	DWORD dwItemId;
	struct INVFREECHAINB *ptNext;
};

struct INVFREECHAINC
{
	DWORD dwKind;
	DWORD dwKey;
	DWORD dwHire;
	struct INVFREECHAINC *ptNext;
};

static INVGRIDTXT sgtBodyGrid = { NUM_BODYLOCS, 1 };
static INVGRIDTXT sgtBeltGrid = { NUM_BELT_SLOTS, 1 };

#include "../UNITS/UnitRead.h"

static __inline PTINVITEMNODE INVENTORYItemGetNode(HUNIT hItem)
{
	PTITEMDATA ptData;
	int eType;

	if (hItem != NULL)
	{
		eType = UnitGetType(hItem);
		if (eType == UNIT_ITEM)
		{
			ptData = hItem->uTypeData.ptItemData;
			if (ptData != NULL)
				return &ptData->tNode;
			else
				return NULL;
		}
		else
		{
			return NULL;
		}
	}
	else
	{
		return NULL;
	}
}

/* STAND-IN: dropped function: not known if 1.10 calls it (a call leaves nothing); 1.14d has it without a caller: 0063a800 */
void __fastcall INVENTORYNothingFirst(void)
{
}

static __inline HUNIT INVENTORYItemGetGridNext(HUNIT hItem)
{
	PTINVITEMNODE ptNode;

	ptNode = INVENTORYItemGetNode(hItem);
	if (ptNode != NULL)
		return ptNode->ptGridNext;
	return NULL;
}

#include "../UNITS/UnitPosLocal.h"

static __inline void INVENTORYListRemoveItem(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTITEMDATA ptItemData;
	PTINVITEMNODE ptNode, ptOther;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	ptItemData = hItem->uTypeData.ptItemData;
	if (ptItemData == NULL)
		return;
	ptNode = &ptItemData->tNode;
	if (ptNode == NULL)
		return;
	if (ptNode->ptPrev == NULL)
	{
		if (ptInventory->ptFirstItem == hItem)
			ptInventory->ptFirstItem = ptNode->ptNext;
	}
	else
	{
		ptOther = INVENTORYItemGetNode(ptNode->ptPrev);
		if (ptOther != NULL)
			ptOther->ptNext = ptNode->ptNext;
	}
	if (ptNode->ptNext == NULL)
	{
		if (ptInventory->ptLastItem == hItem)
			ptInventory->ptLastItem = ptNode->ptPrev;
	}
	else
	{
		ptOther = INVENTORYItemGetNode(ptNode->ptNext);
		if (ptOther != NULL)
			ptOther->ptPrev = ptNode->ptPrev;
	}
	ptNode->ptNext = NULL;
	ptNode->ptPrev = NULL;
}

static BOOL INVENTORYGridTestFree(PTINVENTORYGRID ptGrid, int nX, int nY, BYTE bWidth, BYTE bHeight)
{
	HUNIT *phRow;
	int x, y;

	for (y = nY; y < nY + bHeight; y++)
	{
		phRow = &ptGrid->pptCells[y * ptGrid->bCols];
		for (x = nX; x < nX + bWidth; x++)
		{
			if (phRow[x] != NULL)
				return FALSE;
		}
	}
	return TRUE;
}

static __inline void INVENTORYGridFill(PTINVENTORYGRID ptGrid, int nX, int nY, BYTE bWidth, BYTE bHeight, HUNIT hItem)
{
	HUNIT *phRow;
	int x, y;

	for (y = nY; y < nY + bHeight; y++)
	{
		phRow = &ptGrid->pptCells[y * ptGrid->bCols];
		for (x = nX; x < nX + bWidth; x++)
			phRow[x] = hItem;
	}
}

static __inline void INVENTORYGridRemoveItem(PTINVENTORYGRID ptGrid, HUNIT hItem, BOOL fWholeSize)
{
	PTITEMDATA ptItemData;
	PTINVITEMNODE ptNode, ptOther;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	ptItemData = hItem->uTypeData.ptItemData;
	if (ptItemData == NULL)
		return;
	ptNode = &ptItemData->tNode;
	if (ptNode == NULL)
		return;
	if (ptNode->ptGridPrev == NULL)
	{
		if (ptGrid->ptFirst == hItem)
			ptGrid->ptFirst = ptNode->ptGridNext;
	}
	else
	{
		ptOther = INVENTORYItemGetNode(ptNode->ptGridPrev);
		if (ptOther != NULL)
			ptOther->ptGridNext = ptNode->ptGridNext;
	}
	if (ptNode->ptGridNext == NULL)
	{
		if (ptGrid->ptLast == hItem)
			ptGrid->ptLast = ptNode->ptGridPrev;
	}
	else
	{
		ptOther = INVENTORYItemGetNode(ptNode->ptGridNext);
		if (ptOther != NULL)
			ptOther->ptGridPrev = ptNode->ptGridPrev;
	}
	if (ptGrid->pptCells != NULL)
	{
		if (fWholeSize)
		{
			HUNIT *phRow;
			int x, y;
			BYTE bWidth, bHeight;
			int nX, nY;

			nX = UnitReadX(hItem);
			nY = UnitReadY(hItem);
#line 406
			ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
			for (y = nY; y < nY + bHeight; y++)
			{
				phRow = &ptGrid->pptCells[ptGrid->bCols * y];
				for (x = nX; x < nX + bWidth; x++)
					phRow[x] = NULL;
			}
		}
		else
		{
			int nX = UnitReadX(hItem);
			int nY = UnitReadY(hItem);
			ptGrid->pptCells[ptGrid->bCols * nY + nX] = NULL;
		}
	}
	ptNode->ptGridNext = NULL;
	ptNode->ptGridPrev = NULL;
	ptNode->nGrid = 0;
}

/* STAND-IN: dropped function: not known if 1.10 calls it (an expanded call leaves the same bytes); 1.14d has it without a caller: 0063aad0 */
BOOL __fastcall INVENTORYIsItem(HUNIT hUnit)
{
	return hUnit != NULL && hUnit->eType == UNIT_ITEM;
}

BOOL __fastcall INVENTORYUnlinkItem(HUNIT hItem)
{
	PTINVITEMNODE ptNode;
	PTINVENTORY ptInventory;
	int nGrid;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	ptNode = INVENTORYItemGetNode(hItem);
	if (ptNode == NULL)
		return FALSE;
	ptInventory = ptNode->ptInventory;
	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (ptNode->nGrid > 0)
	{
		nGrid = ptNode->nGrid - 1;
		if (ptInventory->nGrids > nGrid)
			INVENTORYGridRemoveItem(&ptInventory->ptGrids[nGrid], hItem, nGrid >= INVGRID_BELT);
	}
	if (ptInventory->ptCursorItem == hItem)
	{
		ptInventory->ptCursorItem = NULL;
	}
	else
	{
		INVENTORYListRemoveItem(ptInventory, hItem);
		ptInventory->nItems--;
	}
	ptNode->ptInventory = NULL;
	ptNode->nGrid = 0;
	ptNode->nCategory = INVCATEGORY_NONE;
	ITEMSDataSetOwnerId(hItem, -1);
	if (ptInventory->ptOwner != NULL)
		StatsUnitRemoveDye(ptInventory->ptOwner, hItem);
	if (ptInventory->dwWeaponItemId == UnitGetId(hItem))
		ptInventory->dwWeaponItemId = -1;
	return TRUE;
}

PTINVENTORY __stdcall INVENTORYCreate(struct D2POOLSYSTEM *pPool, HUNIT hOwner)
{
	PTINVENTORY ptInventory;

	if (pPool == NULL && hOwner != NULL)
		pPool = hOwner->pMemPool;
#line 554
	ptInventory = (PTINVENTORY)D2ALLOCPOOL(pPool, sizeof(INVENTORY));
	if (ptInventory == NULL)
		return NULL;
	memset(ptInventory, 0, sizeof(INVENTORY));
	ptInventory->dwMagic = INVENTORY_MAGIC;
	ptInventory->pPool = pPool;
	ptInventory->ptOwner = hOwner;
	if (hOwner != NULL)
	{
		hOwner->ptInventory = ptInventory;
		ptInventory->dwOwnerId = UnitGetId(hOwner);
	}
	return ptInventory;
}

void __stdcall INVENTORYDestroy(PTINVENTORY ptInventory)
{
	struct INVFREECHAINB *ptB, *ptBNext;
	struct INVFREECHAINC *ptC, *ptCNext;
	PTINVENTORYGRID ptGrid;
	int i;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	if (ptInventory->ptCursorItem != NULL)
		INVENTORYUnlinkItem(ptInventory->ptCursorItem);
	while (ptInventory->ptFirstItem != NULL)
		INVENTORYUnlinkItem(ptInventory->ptFirstItem);
	for (i = 0; i < ptInventory->nGrids; i++)
	{
		ptGrid = &ptInventory->ptGrids[i];
		if (ptGrid->pptCells != NULL)
		{
#line 606
			D2FREEPOOL(ptInventory->pPool, ptGrid->pptCells);
		}
	}
	if (ptInventory->ptGrids != NULL)
	{
#line 612
		D2FREEPOOL(ptInventory->pPool, ptInventory->ptGrids);
	}
	if (ptInventory->ptOwner != NULL)
		ptInventory->ptOwner->ptInventory = 0;
	for (ptB = ptInventory->ptFirstDeltaNode; ptB != NULL; ptB = ptBNext)
	{
		ptBNext = ptB->ptNext;
#line 624
		D2FREEPOOL(ptInventory->pPool, ptB);
	}
	for (ptC = ptInventory->ptFirstTrackedNode; ptC != NULL; ptC = ptCNext)
	{
		ptCNext = ptC->ptNext;
#line 632
		D2FREEPOOL(ptInventory->pPool, ptC);
	}
#line 636
	D2FREEPOOL(ptInventory->pPool, ptInventory);
}

BOOL __stdcall INVENTORYTestHasItem(PTINVENTORY ptInventory, HUNIT hItemKey)
{
	PTINVITEMNODE ptNode;

	if (ptInventory == NULL)
		return FALSE;
	ptNode = INVENTORYItemGetNode(hItemKey);
	if (ptNode == NULL)
		return FALSE;
	if (ptNode->ptInventory == ptInventory)
		return TRUE;
	return FALSE;
}

HUNIT __stdcall INVENTORYRemoveItem(PTINVENTORY ptInventory, HUNIT hItemKey)
{
	if (ptInventory != NULL && UnitGetType(hItemKey) == UNIT_ITEM && INVENTORYTestHasItem(ptInventory, hItemKey))
	{
		INVENTORYUnlinkItem(hItemKey);
		return hItemKey;
	}
	return NULL;
}

static PTINVENTORYGRID INVENTORYGetGrid(PTINVENTORY ptInventory, int nGrid, INVGRIDTXT *ptSize)
{
	PTINVENTORYGRID ptGrid;
	BYTE bRows;

	if (ptInventory->nGrids > nGrid)
	{
		ptGrid = &ptInventory->ptGrids[nGrid];
		if (ptSize == NULL)
		{
			if (ptGrid->pptCells == NULL)
				return NULL;
		}
		else
		{
			if (ptGrid->pptCells == NULL)
			{
				ptGrid->bCols = ptSize->gridX;
				bRows = ptSize->gridY;
				ptGrid->bRows = bRows;
#line 718
				ptGrid->pptCells = (HUNIT *)D2ALLOCPOOL(ptInventory->pPool, ptGrid->bCols * ptGrid->bRows * sizeof(HUNIT));
				memset(ptGrid->pptCells, 0, ptGrid->bRows * ptGrid->bCols * sizeof(HUNIT));
			}
			if (ptGrid->bCols != ptSize->gridX || ptGrid->bRows != ptSize->gridY)
				return NULL;
		}
	}
	else
	{
		if (ptSize == NULL)
			return NULL;
#line 737
		ptInventory->ptGrids = (PTINVENTORYGRID)ErrorManagerPoolRealloc(ptInventory->pPool, ptInventory->ptGrids, (nGrid + 1) * sizeof(INVENTORYGRID), D2_THIS_FILE, __LINE__, 0);
		memset(&ptInventory->ptGrids[ptInventory->nGrids], 0, (nGrid - ptInventory->nGrids + 1) * sizeof(INVENTORYGRID));
		ptInventory->nGrids = nGrid + 1;
		ptGrid = &ptInventory->ptGrids[nGrid];
		ptGrid->bCols = ptSize->gridX;
		bRows = ptSize->gridY;
		ptGrid->bRows = bRows;
#line 744
		ptGrid->pptCells = (HUNIT *)D2ALLOCPOOL(ptInventory->pPool, ptGrid->bCols * ptGrid->bRows * sizeof(HUNIT));
		memset(ptGrid->pptCells, 0, ptGrid->bRows * ptGrid->bCols * sizeof(HUNIT));
	}
	return ptGrid;
}

static __inline void INVENTORYListAppendItem(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTITEMDATA ptItemData;
	PTINVITEMNODE ptNode, ptLast;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	ptItemData = hItem->uTypeData.ptItemData;
	if (ptItemData == NULL)
		return;
	ptNode = &ptItemData->tNode;
	if (ptNode == NULL)
		return;
	if (ptInventory->ptLastItem != NULL)
	{
		ptLast = INVENTORYItemGetNode(ptInventory->ptLastItem);
		if (ptLast != NULL)
			ptLast->ptNext = hItem;
	}
	else
	{
		ptInventory->ptFirstItem = hItem;
	}
	ptNode->ptPrev = ptInventory->ptLastItem;
	ptInventory->ptLastItem = hItem;
	ptNode->ptInventory = ptInventory;
}

static __inline void INVENTORYGridAppendItem(PTINVENTORY ptInventory, PTINVENTORYGRID ptGrid, HUNIT hItem)
{
	PTITEMDATA ptItemData;
	PTINVITEMNODE ptNode, ptLast;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	ptItemData = hItem->uTypeData.ptItemData;
	if (ptItemData == NULL)
		return;
	ptNode = &ptItemData->tNode;
	if (ptNode == NULL || ptNode->ptInventory != ptInventory)
		return;
	if (ptGrid->ptLast != NULL)
	{
		ptLast = INVENTORYItemGetNode(ptGrid->ptLast);
		if (ptLast != NULL)
			ptLast->ptGridNext = hItem;
	}
	else
	{
		ptGrid->ptFirst = hItem;
	}
	ptNode->ptGridPrev = ptGrid->ptLast;
	ptGrid->ptLast = hItem;
}

static __inline BOOL INVENTORYUnitTestFlag(HUNIT hUnit, int nBit)
{
	if (hUnit == NULL)
		return FALSE;
	return (hUnit->dwFlags >> nBit) & 1;
}

static BOOL INVENTORYPutItemInGrid(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nGrid, int nRecord, DWORD dwClient)
{
	PTINVITEMNODE ptNode;
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	BYTE bWidth, bHeight;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	ptNode = INVENTORYItemGetNode(hItem);
	if (ptNode == NULL)
		return FALSE;
#line 866
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth <= 0 || bHeight <= 0)
		return FALSE;
	if (nGrid >= INVGRID_PAGES)
	{
		InvTblsGetGrid(nRecord, 0, &tGrid);
		if (nX < 0 || nX + bWidth > tGrid.gridX || nY < 0 || nY + bHeight > tGrid.gridY)
			return FALSE;
		ptGrid = INVENTORYGetGrid(ptInventory, nGrid, &tGrid);
	}
	else
	{
		bWidth = 1;
		bHeight = 1;
		switch (nGrid)
		{
		case INVGRID_BODY:
			ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
			break;
		case INVGRID_BELT:
			ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BELT, &sgtBeltGrid);
			break;
		default:
			return FALSE;
		}
	}
	if (ptGrid == NULL)
		return FALSE;
	if (!INVENTORYGridTestFree(ptGrid, nX, nY, bWidth, bHeight))
		return FALSE;
	if (UnitGetMode(hItem) == ITEMMODE_ONGROUND && UnitGetPathRoom(hItem))
	{
		if (INVENTORYUnitTestFlag(hItem, 26))
			DungeonRoomAddNode(UnitGetPathRoom(hItem), UnitGetType(hItem), UnitGetId(hItem));
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
	}
	INVENTORYUnlinkItem(hItem);
	INVENTORYListAppendItem(ptInventory, hItem);
	INVENTORYGridAppendItem(ptInventory, ptGrid, hItem);
	INVENTORYGridFill(ptGrid, nX, nY, bWidth, bHeight, hItem);
	ptNode->nGrid = nGrid + 1;
	ptInventory->nItems++;
	UnitSetX(hItem, nX);
	UnitSetY(hItem, nY);
	if (ptInventory->ptOwner != NULL && UnitGetType(ptInventory->ptOwner) == UNIT_PLAYER)
		ITEMSDataSetOwnerId(hItem, UnitGetId(ptInventory->ptOwner));
	else
		ITEMSDataSetOwnerId(hItem, -1);
	if (nGrid >= INVGRID_PAGES)
		ITEMSDataSetPage(hItem, nGrid - INVGRID_PAGES);
	switch (nGrid)
	{
	case INVGRID_BODY:
		if (nX < NUM_WORN_BODYLOCS)
			ptNode->nCategory = INVCATEGORY_BODY;
		else
			ptNode->nCategory = INVCATEGORY_SWAPBODY;
		break;
	case INVGRID_BELT:
		ptNode->nCategory = INVCATEGORY_BELT;
		break;
	default:
		ptNode->nCategory = INVCATEGORY_PAGE;
		break;
	}
	return TRUE;
}

BOOL __stdcall INVENTORYAddItem(PTINVENTORY ptInventory, HUNIT hItem, DWORD dwCategory)
{
	PTINVITEMNODE ptNode;
	int eType;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (ptInventory->ptOwner == NULL)
		return TRUE;
	if (hItem == NULL)
		return FALSE;
	eType = UnitGetType(hItem);
	if (eType != UNIT_ITEM)
		return FALSE;
	if (UnitGetType(ptInventory->ptOwner) != eType)
		return TRUE;
	ptNode = INVENTORYItemGetNode(hItem);
	if (ptNode == NULL)
		return FALSE;
	INVENTORYUnlinkItem(hItem);
	INVENTORYListAppendItem(ptInventory, hItem);
	UnitSetX(hItem, ptInventory->nItems);
	UnitSetY(hItem, 0);
	ptNode->nGrid = 0;
	ptNode->nCategory = INVCATEGORY_PAGE;
	ptInventory->nItems++;
	ITEMSDataSetOwnerId(hItem, -1);
	return TRUE;
}

PTINVLISTNODE __stdcall INVENTORYGetCategoryListHead(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return NULL;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	return ptInventory->ptFirstItem;
}

void * __stdcall INVENTORYGetCategoryListHeadAlt(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return NULL;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	return ptInventory->ptLastItem;
}

static BOOL INVENTORYGridTestFits(PTINVENTORYGRID ptGrid, int nX, int nY, BYTE bWidth, BYTE bHeight)
{
	if (nX + bWidth > ptGrid->bCols || nY + bHeight > ptGrid->bRows)
		return FALSE;
	return INVENTORYGridTestFree(ptGrid, nX, nY, bWidth, bHeight);
}

static BYTE INVENTORYCountNeighbours(PTINVENTORYGRID ptGrid, int nX, int nY, BYTE bWidth, BYTE bHeight)
{
	int nTaken;
	int nOther;
	int i;

	nTaken = 0;
	if (nX > 0)
	{
		nOther = nX - 1;
		for (i = nY; i < nY + bHeight; i++)
		{
			if (ptGrid->pptCells[i * ptGrid->bCols + nOther] != NULL)
				nTaken++;
		}
	}
	else
		nTaken = bHeight;
	nOther = nX + bWidth;
	if (nOther < ptGrid->bCols)
	{
		for (i = nY; i < nY + bHeight; i++)
		{
			if (ptGrid->pptCells[i * ptGrid->bCols + nOther] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bHeight;
	if (nY > 0)
	{
		nOther = nY - 1;
		for (i = nX; i < nX + bWidth; i++)
		{
			if (ptGrid->pptCells[nOther * ptGrid->bCols + i] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bWidth;
	nOther = nY + bHeight;
	if (nOther < ptGrid->bRows)
	{
		for (i = nX; i < nX + bWidth; i++)
		{
			if (ptGrid->pptCells[nOther * ptGrid->bCols + i] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bWidth;
	if (nTaken >= 2 * (bWidth + bHeight))
		nTaken = 255;
	return (BYTE)nTaken;
}

static BOOL INVENTORYFindBestFromEnd(PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	BYTE bBest, bTaken;
	int x, y;

	bBest = 0;
	for (x = ptGrid->bCols - 1; x >= 0; x--)
	{
		for (y = ptGrid->bRows - 1; y >= 0; y--)
		{
			if (ptGrid->pptCells[y * ptGrid->bCols + x] == NULL && INVENTORYGridTestFits(ptGrid, x, y, bWidth, bHeight))
			{
				bTaken = INVENTORYCountNeighbours(ptGrid, x, y, bWidth, bHeight);
				if (bTaken > bBest)
				{
					bBest = bTaken;
					*pnX = x;
					*pnY = y;
					if (bTaken == 255)
						return TRUE;
				}
			}
		}
	}
	return bBest > 0;
}

static __inline BOOL INVENTORYFindLast(PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	int x, y;

	for (x = ptGrid->bCols - 1; x >= 0; x--)
	{
		for (y = 0; y < ptGrid->bRows; y++)
		{
			if (ptGrid->pptCells[y * ptGrid->bCols + x] == NULL && INVENTORYGridTestFits(ptGrid, x, y, bWidth, bHeight))
			{
				*pnX = x;
				*pnY = y;
				return TRUE;
			}
		}
	}
	return FALSE;
}

static BOOL INVENTORYFindBestFromStart(PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	BYTE bBest, bTaken;
	int x, y;

	bBest = 0;
	for (y = 0; y < ptGrid->bRows; y++)
	{
		for (x = 0; x < ptGrid->bCols; x++)
		{
			if (ptGrid->pptCells[y * ptGrid->bCols + x] == NULL && INVENTORYGridTestFits(ptGrid, x, y, bWidth, bHeight))
			{
				bTaken = INVENTORYCountNeighbours(ptGrid, x, y, bWidth, bHeight);
				if (bTaken > bBest)
				{
					bBest = bTaken;
					*pnX = x;
					*pnY = y;
					if (bTaken == 255)
						return TRUE;
				}
			}
		}
	}
	return bBest > 0;
}

static BOOL INVENTORYFindFirst(PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	int x, y;

	for (x = 0; x < ptGrid->bCols; x++)
	{
		for (y = 0; y < ptGrid->bRows; y++)
		{
			if (ptGrid->pptCells[y * ptGrid->bCols + x] == NULL && INVENTORYGridTestFits(ptGrid, x, y, bWidth, bHeight))
			{
				*pnX = x;
				*pnY = y;
				return TRUE;
			}
		}
	}
	return FALSE;
}

static __inline BOOL INVENTORYFindSpaceOneHigh(PTINVENTORY ptInventory, PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	if (ptInventory == NULL)
		return FALSE;
	if (ptInventory->ptOwner != NULL && UnitGetType(ptInventory->ptOwner) == UNIT_PLAYER)
		return INVENTORYFindBestFromEnd(ptGrid, pnX, pnY, bWidth, bHeight);
	return INVENTORYFindLast(ptGrid, pnX, pnY, bWidth, bHeight);
}

static __inline BOOL INVENTORYFindSpaceTall(PTINVENTORY ptInventory, PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	if (ptInventory == NULL)
		return FALSE;
	if (ptInventory->ptOwner != NULL && UnitGetType(ptInventory->ptOwner) == UNIT_PLAYER)
		return INVENTORYFindBestFromStart(ptGrid, pnX, pnY, bWidth, bHeight);
	return INVENTORYFindFirst(ptGrid, pnX, pnY, bWidth, bHeight);
}

static __inline BOOL INVENTORYFindSpaceTwoByTwo(PTINVENTORY ptInventory, PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	if (ptInventory == NULL)
		return FALSE;
	if (ptInventory->ptOwner != NULL && UnitGetType(ptInventory->ptOwner) == UNIT_PLAYER)
		return INVENTORYFindBestFromStart(ptGrid, pnX, pnY, bWidth, bHeight);
	return INVENTORYFindFirst(ptGrid, pnX, pnY, bWidth, bHeight);
}

static __inline BOOL INVENTORYFindSpaceAny(PTINVENTORY ptInventory, PTINVENTORYGRID ptGrid, int *pnX, int *pnY, BYTE bWidth, BYTE bHeight)
{
	if (ptInventory == NULL)
		return FALSE;
	if (ptInventory->ptOwner != NULL && UnitGetType(ptInventory->ptOwner) == UNIT_PLAYER)
		return INVENTORYFindBestFromStart(ptGrid, pnX, pnY, bWidth, bHeight);
	return INVENTORYFindFirst(ptGrid, pnX, pnY, bWidth, bHeight);
}

BOOL __stdcall INVENTORYFindFreeSpace(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, int *pnX, int *pnY, BYTE bPage)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	BYTE bWidth, bHeight;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM || INVENTORYItemGetNode(hItem) == NULL)
		return FALSE;
#line 1449
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth <= 0 || bHeight <= 0)
		return FALSE;
	InvTblsGetGrid(nRecord, 0, &tGrid);
	ptGrid = INVENTORYGetGrid(ptInventory, bPage + INVGRID_PAGES, &tGrid);
	if (ptGrid == NULL)
		return FALSE;
	if (bHeight == 1)
		return INVENTORYFindSpaceOneHigh(ptInventory, ptGrid, pnX, pnY, bWidth, bHeight);
	if (bHeight == 3 && bWidth <= 2)
		return INVENTORYFindSpaceTall(ptInventory, ptGrid, pnX, pnY, bWidth, bHeight);
	if (bHeight == 2 && bWidth == 2)
		return INVENTORYFindSpaceTwoByTwo(ptInventory, ptGrid, pnX, pnY, bWidth, bHeight);
	return INVENTORYFindSpaceAny(ptInventory, ptGrid, pnX, pnY, bWidth, bHeight);
}

BOOL __stdcall INVENTORYPlaceItem(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, DWORD dwClient, BYTE bPage, const char *szFile, int nLine)
{
	int nX, nY;

	if (ptInventory != NULL && UnitGetType(hItem) == UNIT_ITEM && INVENTORYFindFreeSpace(ptInventory, hItem, nRecord, &nX, &nY, bPage))
		return INVENTORYPutItemInGrid(ptInventory, hItem, nX, nY, bPage + INVGRID_PAGES, nRecord, dwClient);
	return FALSE;
}

/* STAND-IN: dropped function: not known if 1.10 calls it (a call leaves nothing); 1.14d has it without a caller: 0063b9c0 */
void __fastcall INVENTORYNothingSecond(void)
{
}

BOOL __stdcall INVENTORYTestPlaceAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, int *pnCount, BYTE bPage)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	BYTE bWidth, bHeight;
	HUNIT hCell;
	BOOL fFree;
	int x, y;

	*pnCount = 0;
	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (bPage == INVPAGE_NONE)
		return FALSE;
	if (nX < 0 || nY < 0)
		return FALSE;
#line 1619
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth <= 0 || bHeight <= 0)
		return FALSE;
	InvTblsGetGrid(nRecord, 0, &tGrid);
	ptGrid = INVENTORYGetGrid(ptInventory, bPage + INVGRID_PAGES, &tGrid);
	if (ptGrid == NULL)
		return FALSE;
	fFree = TRUE;
	for (y = nY; y < nY + bHeight; y++)
	{
		if (y >= ptGrid->bRows)
		{
			fFree = FALSE;
			break;
		}
		for (x = nX; x < nX + bWidth; x++)
		{
			if (x >= ptGrid->bCols)
			{
				fFree = FALSE;
				break;
			}
			hCell = ptGrid->pptCells[y * ptGrid->bCols + x];
			if (hCell != NULL)
			{
				fFree = FALSE;
				if (*phItemFound == hCell)
					break;
				*phItemFound = hCell;
				(*pnCount)++;
			}
		}
	}
	return fFree;
}

BOOL __stdcall INVENTORYTestSwapAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, BYTE bPage, BOOL fNoCube)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	BYTE bWidth, bHeight;
	PTITEMSTXT ptItemStats;
	HUNIT hCell, hLast;
	int nFound;
	int x, y;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (bPage == INVPAGE_NONE)
		return FALSE;
	if (nX < 0 || nY < 0)
		return FALSE;
#line 1720
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth <= 0 || bHeight <= 0)
		return FALSE;
	InvTblsGetGrid(nRecord, 0, &tGrid);
	ptGrid = INVENTORYGetGrid(ptInventory, bPage + INVGRID_PAGES, &tGrid);
	if (ptGrid == NULL)
		return FALSE;
	if (nY + bHeight > ptGrid->bRows || nX + bWidth > ptGrid->bCols)
		return FALSE;
	hLast = NULL;
	nFound = 0;
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
		{
			hCell = ptGrid->pptCells[y * ptGrid->bCols + x];
			if (hCell != NULL)
			{
				*phItemFound = hCell;
				ptItemStats = ItemTblsGetItemStats(UnitGetClass(hCell));
				if (fNoCube && ptItemStats->code == 544763746)
					return FALSE;
				if (hCell != hLast)
				{
					hLast = hCell;
					nFound++;
				}
			}
		}
	}
	if (nFound > 1)
	{
		*phItemFound = NULL;
		return FALSE;
	}
	return TRUE;
}

/* STAND-IN: dropped function: not known if 1.10 calls it (an expanded call leaves the same bytes); 1.14d has it without a caller: 0063bcb0 */
BOOL __stdcall INVENTORYTestAlways(DWORD dwUnused1, DWORD dwUnused2, DWORD dwUnused3, DWORD dwUnused4)
{
	return TRUE;
}

BOOL __stdcall INVENTORYPlaceItemAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage)
{
	if (ptInventory == NULL)
		return FALSE;
	return INVENTORYPutItemInGrid(ptInventory, hItem, nX, nY, bPage + INVGRID_PAGES, nRecord, dwClient);
}

void __stdcall INVENTORYRemoveItemAt(DWORD dwUnused1, DWORD dwUnused2, PTINVENTORY ptInventory, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage)
{
}

void __stdcall INVENTORYClearGrid(PTINVENTORY ptInventory)
{
}

HUNIT __stdcall INVENTORYGetItemAt(PTINVENTORY ptInventory, int nCurrRow, int nCurrCol, int *pnItemX, int *pnItemY, int nRecord, BYTE bPage)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	HUNIT hItem;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	InvTblsGetGrid(nRecord, 0, &tGrid);
	ptGrid = INVENTORYGetGrid(ptInventory, bPage + INVGRID_PAGES, &tGrid);
	if (ptGrid == NULL)
		return NULL;
	if (nCurrRow < 0 || nCurrRow > ptGrid->bCols || nCurrCol < 0 || nCurrCol > ptGrid->bRows)
		return NULL;
	hItem = ptGrid->pptCells[nCurrCol * ptGrid->bCols + nCurrRow];
	if (hItem == NULL)
		return NULL;
	*pnItemX = UnitReadX(hItem);
	*pnItemY = UnitReadY(hItem);
	return hItem;
}

BOOL __stdcall INVENTORYSetLocSlot(PTINVENTORY ptInventory, HUNIT hValue, int nIndex)
{
	if (ptInventory == NULL)
		return FALSE;
	if (nIndex < 0 || nIndex >= NUM_BODYLOCS)
		return FALSE;
	return INVENTORYPutItemInGrid(ptInventory, hValue, nIndex, 0, INVGRID_BODY, 0, 0);
}

HUNIT __stdcall INVENTORYGetLocSlot(PTINVENTORY ptInventory, int nIndex)
{
	PTINVENTORYGRID ptGrid;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	if (nIndex < 0 || nIndex >= NUM_BODYLOCS)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return NULL;
	return ptGrid->pptCells[nIndex];
}

static __inline HUNIT INVENTORYGetWornItem(PTINVENTORY ptInventory, int nLoc)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hItem;

	if (ptInventory->dwMagic != INVENTORY_MAGIC)
	{
		hItem = NULL;
	}
	else
	{
		ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
		if (ptGrid == NULL)
			hItem = NULL;
		else
			hItem = ptGrid->pptCells[nLoc];
	}
	return hItem;
}

void __stdcall INVENTORYClearLocSlot(PTINVENTORY ptInventory, int nIndex)
{
}

void __stdcall INVENTORYGetEquipField(HUNIT hUnit, PTINVENTORY ptInventory, HUNIT *phItem, DWORD dwSlotSel)
{
	PTINVENTORYGRID ptGrid;
	BOOL fTwoHands;
	int nLoc;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	fTwoHands = INVENTORYTestCanEquipSlot(hUnit, ptInventory) == 2;
	nLoc = dwSlotSel;
	if (*phItem != NULL || nLoc < 0 || nLoc >= NUM_BODYLOCS)
		return;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return;
	if (nLoc == BODYLOC_RARM)
	{
		if (fTwoHands)
			*phItem = ptGrid->pptCells[5];
	}
	else if (nLoc == BODYLOC_LARM)
	{
		if (fTwoHands)
			*phItem = ptGrid->pptCells[4];
	}
}

BOOL __stdcall INVENTORYTestEquipCompat(PTINVENTORY hInventory, DWORD dwWeaponClass)
{
	HUNIT hItem;

	if (hInventory == NULL)
		return FALSE;
	hItem = INVENTORYGetWornItem(hInventory, BODYLOC_LARM);
	if (ITEMSTestEffectsActive(hItem) && ITEMSTestTypeWClassEqual(hItem, dwWeaponClass))
		return TRUE;
	hItem = INVENTORYGetWornItem(hInventory, BODYLOC_RARM);
	if (ITEMSTestEffectsActive(hItem) && ITEMSTestTypeWClassEqual(hItem, dwWeaponClass))
		return TRUE;
	return FALSE;
}

HUNIT __stdcall INVENTORYFindEquippedMatch(PTINVENTORY ptInventory)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hItem;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	if (ptInventory->dwWeaponItemId == -1)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid != NULL)
	{
		hItem = ptGrid->pptCells[5];
		if (hItem != NULL && ITEMSIsA(hItem, ITEMTYPE_WEAPON) && UnitGetId(hItem) == ptInventory->dwWeaponItemId)
			return hItem;
	}
	if (ptInventory->dwMagic == INVENTORY_MAGIC)
	{
		ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
		if (ptGrid != NULL)
		{
			hItem = ptGrid->pptCells[4];
			if (hItem != NULL && ITEMSIsA(hItem, ITEMTYPE_WEAPON) && UnitGetId(hItem) == ptInventory->dwWeaponItemId)
				return hItem;
		}
	}
	return NULL;
}

HUNIT __stdcall INVENTORYGetSecondWeapon(PTINVENTORY ptInventory)
{
	HUNIT hItem, hItem5, hItem4;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	if (ptInventory->dwWeaponItemId == -1)
		return NULL;
	hItem = INVENTORYGetLocSlot(ptInventory, 5);
	if (hItem != NULL)
	{
		hItem5 = hItem;
		if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON))
			hItem5 = NULL;
	}
	else
	{
		hItem5 = NULL;
	}
	hItem4 = INVENTORYGetLocSlot(ptInventory, 4);
	if (hItem4 == NULL || !ITEMSIsA(hItem4, ITEMTYPE_WEAPON))
		hItem4 = NULL;
	if (hItem5 != NULL && UnitGetId(hItem5) == ptInventory->dwWeaponItemId)
		return hItem4;
	if (hItem4 != NULL && UnitGetId(hItem4) == ptInventory->dwWeaponItemId)
		return hItem5;
	return NULL;
}

HUNIT __stdcall INVENTORYGetBodyLocItem(PTINVENTORY ptInventory, int nLoc)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hItem, hWeapon;
	int nClass;
	int i;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return NULL;
	hWeapon = INVENTORYFindEquippedMatch(ptInventory);
	for (i = 0; i < NUM_WORN_BODYLOCS; i++)
	{
		hItem = ptGrid->pptCells[i];
		if (hItem == NULL)
			continue;
		nClass = ITEMSGetWClassIndex(hItem);
		if (nClass == 2 || nClass == 3 || nClass == 12)
		{
			if (nLoc == BODYLOC_RRING)
			{
				if (hItem != hWeapon)
					return hItem;
			}
			else if (nLoc == BODYLOC_LARM && hItem == hWeapon)
				return hItem;
		}
		else if (ITEMSGetTypeComponent(hItem) == nLoc)
			return hItem;
	}
	return NULL;
}

int __stdcall INVENTORYFindSlotIndex(PTINVENTORY ptInventory, HUNIT hItem)
{
	int nLoc;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC || UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	nLoc = UnitReadX(hItem);
	if (nLoc >= NUM_WORN_BODYLOCS)
		return 0;
	return nLoc;
}

int __stdcall INVENTORYGetSlotIndex(PTINVENTORY ptInventory, HUNIT hItem)
{
	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC || UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	return UnitReadX(hItem);
}

void __stdcall INVENTORYSetCursorItem(PTINVENTORY ptInventory, HUNIT hCursorItem)
{
	HUNIT hItem;
	PTINVITEMNODE ptNode;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	hItem = hCursorItem;
	if (hItem == NULL)
	{
		hItem = ptInventory->ptCursorItem;
		if (INVENTORYItemGetNode(hItem) != NULL)
			INVENTORYUnlinkItem(hItem);
		return;
	}
	ptNode = INVENTORYItemGetNode(hItem);
	if (ptNode != NULL)
	{
		ptInventory->ptCursorItem = hItem;
		ptNode->ptInventory = ptInventory;
	}
}

HUNIT __stdcall INVENTORYGetCursorItem(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return NULL;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	return ptInventory->ptCursorItem;
}

static __inline PTINVENTORYGRID INVENTORYGetBackpack(PTINVENTORY ptInventory, INVGRIDTXT *ptGridTxt)
{
	INVGRIDTXT *ptSize;
	int nRecord;

	ptSize = NULL;
	if (UnitGetType(ptInventory->ptOwner) == UNIT_PLAYER)
	{
		nRecord = UnitGetInvRecordIndex(ptInventory->ptOwner, 0, TRUE);
		InvTblsGetGrid(nRecord, 0, ptGridTxt);
		ptSize = ptGridTxt;
	}
	return INVENTORYGetGrid(ptInventory, INVGRID_PAGES, ptSize);
}

HUNIT __stdcall INVENTORYFindGridStack(PTINVENTORY ptInventory, HUNIT hItem, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	HUNIT hCur;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetBackpack(ptInventory, &tGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (ITEMSTestCanStack(hCur, hItem) && StatsUnitGetValue(hCur, STATS_QUANTITY, 0) < (int)ITEMSGetTypeMaxStack(hCur))
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedStack(PTINVENTORY ptInventory, HUNIT hItem, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hCur;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (ITEMSTestCanStack(hCur, hItem) && StatsUnitGetValue(hCur, STATS_QUANTITY, 0) < (int)ITEMSGetTypeMaxStack(hCur))
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindGridBook(PTINVENTORY ptInventory, HUNIT hItem2, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	HUNIT hCur;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetBackpack(ptInventory, &tGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (ITEMSGetType(hCur) == ITEMTYPE_TOME && ITEMSDataGetMagicSuffixAt(hCur, 0) == ITEMSDataGetMagicSuffixAt(hItem2, 0) && StatsUnitGetValue(hCur, STATS_QUANTITY, 0) < (int)ITEMSGetTypeMaxStack(hCur))
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

int __stdcall INVENTORYCountFreeCells(HUNIT hUnit)
{
	return 0;
}

static __inline BOOL INVENTORYSetBeltSlot(PTINVENTORY ptInventory, HUNIT hItem, int nSlot)
{
	if (ptInventory == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (nSlot < 0 || nSlot >= NUM_BELT_SLOTS)
		return FALSE;
	return INVENTORYPutItemInGrid(ptInventory, hItem, nSlot, 0, INVGRID_BELT, 0, 0);
}

BOOL __stdcall INVENTORYPlaceBeltItem(PTINVENTORY ptInventory, HUNIT hItem, int nSlot)
{
	BYTE bWidth, bHeight;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
#line 2728
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	return INVENTORYSetBeltSlot(ptInventory, hItem, nSlot);
}

void __stdcall INVENTORYClearBeltSlot(PTINVENTORY ptInventory, int nSlot)
{
}

DWORD __stdcall INVENTORYTestItemFits(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTINVENTORYGRID ptGrid;
	PTITEMSTXT ptItemStats;
	int i;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL || ptItemStats->code == 543388521 || ptItemStats->code == 543388532)
		return FALSE;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BELT, &sgtBeltGrid);
	if (ptGrid == NULL)
		return FALSE;
	for (i = 0; i < 4; i++)
	{
		if (ptGrid->pptCells[i] != NULL && ITEMSTestTypeGroupMatch(hItem, ptGrid->pptCells[i]))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall INVENTORYFindBeltSlot(PTINVENTORY ptInventory, HUNIT hItem, int *pnSlot)
{
	PTINVENTORYGRID ptGrid;
	BELTSTXT tBelt;
	BYTE bWidth, bHeight;
	PTITEMSTXT ptItemStats;
	HUNIT hBelt;
	int nBelt;
	int i, j;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
#line 2852
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	hBelt = INVENTORYGetWornItem(ptInventory, BODYLOC_BELT);
	nBelt = 2;
	if (hBelt != NULL)
		nBelt = UnitGetItemCodeValue(hBelt);
	BeltTblsGetBelt(nBelt, 0, &tBelt);
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BELT, &sgtBeltGrid);
	if (ptGrid == NULL)
		return FALSE;
	for (i = 0; i < 4; i++)
	{
		if (ptGrid->pptCells[i] == NULL || !ITEMSTestTypeGroupMatch(hItem, ptGrid->pptCells[i]))
			continue;
		for (j = i; j < tBelt.numboxes; j += 4)
		{
			if (ptGrid->pptCells[j] == NULL)
			{
				*pnSlot = j;
				return TRUE;
			}
		}
	}
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL || ptItemStats->autobelt == 0)
		return FALSE;
	for (i = 0; i < 4; i++)
	{
		if (ptGrid->pptCells[i] == NULL)
		{
			*pnSlot = i;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __stdcall INVENTORYAddBeltItem(PTINVENTORY ptInventory, HUNIT hItem)
{
	int nSlot;

	nSlot = 0;
	if (!INVENTORYFindBeltSlot(ptInventory, hItem, &nSlot))
		return FALSE;
	return INVENTORYSetBeltSlot(ptInventory, hItem, nSlot);
}

HUNIT __stdcall INVENTORYGetBeltSlot(PTINVENTORY ptInventory, int nSlot)
{
	PTINVENTORYGRID ptGrid;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BELT, &sgtBeltGrid);
	if (ptGrid == NULL)
		return NULL;
	if (nSlot < 0 || nSlot >= NUM_BELT_SLOTS)
		return NULL;
	return ptGrid->pptCells[nSlot];
}

BOOL __stdcall INVENTORYGetBeltSlotFor(PTINVENTORY ptInventory, HUNIT hItem, int nSlot, HUNIT *phItem)
{
	PTITEMSTXT ptItemStats;
	BYTE bWidth, bHeight;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	if (INVENTORYGetGrid(ptInventory, INVGRID_BELT, &sgtBeltGrid) == NULL)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
#line 3014
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL || ptItemStats->useable != 1 || ptItemStats->belt != 1)
		return FALSE;
	*phItem = INVENTORYGetBeltSlot(ptInventory, nSlot);
	return TRUE;
}

BOOL __stdcall INVENTORYFindShieldInHands(PTINVENTORY ptInventory, HUNIT *phItem)
{
	HUNIT hItem;

	if (ptInventory == NULL)
		return FALSE;
	if (phItem != NULL)
		*phItem = NULL;
	hItem = INVENTORYGetWornItem(ptInventory, BODYLOC_RARM);
	if (ITEMSTestEffectsActive(hItem) && ITEMSIsA(hItem, ITEMTYPE_ANYSHIELD))
	{
		if (phItem != NULL)
			*phItem = hItem;
		return TRUE;
	}
	hItem = INVENTORYGetWornItem(ptInventory, BODYLOC_LARM);
	if (ITEMSTestEffectsActive(hItem) && ITEMSIsA(hItem, ITEMTYPE_ANYSHIELD))
	{
		if (phItem != NULL)
			*phItem = hItem;
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall INVENTORYGetWeapon(PTINVENTORY ptInventory, HUNIT *phItem, int *pnLoc, BOOL *pfPrimaryWeapon)
{
	HUNIT hItem, hWeapon;

	if (ptInventory == NULL)
		return FALSE;
	*pfPrimaryWeapon = FALSE;
	hWeapon = INVENTORYFindEquippedMatch(ptInventory);
	hItem = INVENTORYGetWornItem(ptInventory, BODYLOC_RARM);
	if (ITEMSTestEffectsActive(hItem) && ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		*phItem = hItem;
		*pnLoc = 4;
		if (hItem == hWeapon)
			*pfPrimaryWeapon = TRUE;
		return TRUE;
	}
	hItem = INVENTORYGetWornItem(ptInventory, BODYLOC_LARM);
	if (ITEMSTestEffectsActive(hItem) && ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		*phItem = hItem;
		*pnLoc = 5;
		if (hItem == hWeapon)
			*pfPrimaryWeapon = TRUE;
		return TRUE;
	}
	*phItem = NULL;
	return FALSE;
}

BOOL __stdcall INVENTORYTestTorsoArmorWorn(PTINVENTORY ptInventory)
{
	HUNIT hItem;

	hItem = INVENTORYGetLocSlot(ptInventory, 3);
	return hItem != NULL && ITEMSIsA(hItem, ITEMTYPE_BODYARMOR);
}

BOOL __stdcall INVENTORYTestSlotFits(PTINVENTORY ptInventory, DWORD dwItem, int nSlotIndex, DWORD dwRecord)
{
	HUNIT hItem;
	int nX, nY;

	hItem = INVENTORYGetLocSlot(ptInventory, nSlotIndex);
	if (hItem == NULL || dwItem == 0)
		return FALSE;
	return INVENTORYFindFreeSpace(ptInventory, hItem, dwRecord, &nX, &nY, 0) != 0;
}

void __stdcall INVENTORYClearCategoryList(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	while (ptInventory->ptFirstItem != NULL)
		INVENTORYUnlinkItem(ptInventory->ptFirstItem);
}

void * __stdcall INVENTORYGetDeltaListHead(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return NULL;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	return ptInventory->ptFirstDeltaNode;
}

void __stdcall INVENTORYClearDeltaList(PTINVENTORY ptInventory)
{
	struct INVFREECHAINB *ptNode, *ptNext;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 3256
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstDeltaNode = NULL;
	ptInventory->ptLastDeltaNode = NULL;
}

BOOL __stdcall INVENTORYTestHasDeltaKey(PTINVENTORY ptInventory, DWORD dwItemId)
{
	struct INVFREECHAINB *ptNode;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwItemId == dwItemId)
			return TRUE;
	}
	return FALSE;
}

void __stdcall INVENTORYAddDeltaNode(PTINVENTORY ptInventory, HUNIT hItem)
{
	struct INVFREECHAINB *ptNode;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	if (INVENTORYTestHasDeltaKey(ptInventory, UnitGetId(hItem)))
		return;
#line 3334
	ptNode = (struct INVFREECHAINB *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINB));
#line 3335
	D2ASSERT(ptNode);
	memset(ptNode, 0, sizeof(struct INVFREECHAINB));
	ptNode->dwItemId = UnitGetId(hItem);
	if (ptInventory->ptFirstDeltaNode == NULL)
		ptInventory->ptFirstDeltaNode = ptNode;
	else
		ptInventory->ptLastDeltaNode->ptNext = ptNode;
	ptNode->ptNext = NULL;
	ptInventory->ptLastDeltaNode = ptNode;
}

HUNIT __stdcall INVENTORYNodeGetKeyB(PTINVLISTNODE ptNode)
{
	if (ptNode == NULL)
		return NULL;
	return (HUNIT)((struct INVFREECHAINB *)ptNode)->ptNext;
}

DWORD __stdcall INVENTORYNodeGetDeltaItemId(PTINVLISTNODE ptNode)
{
	if (ptNode == NULL)
		return 0;
	return ((struct INVFREECHAINB *)ptNode)->dwItemId;
}

DWORD __stdcall INVENTORYGetCategoryListCount(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return 0;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return 0;
	return ptInventory->nItems;
}

HUNIT __stdcall INVENTORYFindGridItemByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	HUNIT hCur;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetBackpack(ptInventory, &tGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
		if (hCur == NULL)
			return NULL;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (ITEMSIsA(hCur, dwItemType))
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hCur;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (ITEMSIsA(hCur, dwItemType) && UnitReadX(hCur) < NUM_WORN_BODYLOCS)
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedByCode(PTINVENTORY ptInventory, DWORD dwCode, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hCur;
	int nItem;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	if (ItemTblsFindItemByCode(dwCode, &nItem) == NULL)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (UnitGetClass(hCur) == nItem && UnitReadX(hCur) < NUM_WORN_BODYLOCS)
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindGridItemByCode(PTINVENTORY ptInventory, DWORD dwCode, HUNIT hExclude)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hCur;
	int nItem;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	if (ItemTblsFindItemByCode(dwCode, &nItem) == NULL)
		return NULL;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_PAGES, &sgtBodyGrid);
	if (ptGrid == NULL)
		return NULL;
	hCur = ptGrid->ptFirst;
	if (hExclude != NULL)
	{
		while (hCur != NULL && hCur != hExclude)
			hCur = INVENTORYItemGetGridNext(hCur);
	}
	while (hCur != NULL)
	{
		if (UnitGetClass(hCur) == nItem && UnitReadX(hCur) < NUM_WORN_BODYLOCS)
			return hCur;
		hCur = INVENTORYItemGetGridNext(hCur);
	}
	return NULL;
}

DWORD __stdcall INVENTORYCountEquippedSetItems(PTINVENTORY ptInventory, DWORD dwSetRow)
{
	PTINVENTORYGRID ptGrid;
	HUNIT hCur;
	PTINVITEMNODE ptNode;
	int nCount;

	if (ptInventory == NULL)
		return 0;
	nCount = 0;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return nCount;
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_BODY, &sgtBodyGrid);
	if (ptGrid == NULL)
		return 0;
	nCount = 0;
	hCur = ptGrid->ptFirst;
	while (hCur != NULL)
	{
		if (ITEMSDataGetModType(hCur) == ITEMQUAL_SET)
		{
			if (ITEMSDataGetUniqueOrSetRow(hCur) == dwSetRow)
			{
				if (UnitReadX(hCur) < NUM_WORN_BODYLOCS)
					nCount++;
			}
		}
		ptNode = INVENTORYItemGetNode(hCur);
		if (ptNode == NULL)
			return nCount;
		hCur = ptNode->ptGridNext;
	}
	return nCount;
}

void INVENTORYSetActiveWeapon(PTINVENTORY ptInventory, HUNIT hItem, BOOL fActive)
{
	DWORD dwItemId;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC || UnitGetType(hItem) != UNIT_ITEM)
		return;
	dwItemId = UnitGetId(hItem);
	if (fActive)
		ptInventory->dwWeaponItemId = dwItemId;
	else if (ptInventory->dwWeaponItemId == dwItemId)
		ptInventory->dwWeaponItemId = -1;
}

void __stdcall INVENTORYOfferAddDelta(PTINVENTORY hInventory, HUNIT hAddItem)
{
	HUNIT hWeapon;
	BYTE bLoc;

	if (hInventory == NULL)
		return;
	if (UnitGetType(hAddItem) != UNIT_ITEM)
		return;
	if (!ITEMSIsA(hAddItem, ITEMTYPE_WEAPON))
		return;
	bLoc = ITEMSGetCategory(hAddItem);
	if (bLoc != 4 && bLoc != 5)
		return;
	if (!ITEMSTestEffectsActive(hAddItem))
	{
		INVENTORYSetActiveWeapon(hInventory, hAddItem, FALSE);
		return;
	}
	hWeapon = INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon == NULL)
	{
		INVENTORYSetActiveWeapon(hInventory, hAddItem, TRUE);
		return;
	}
	if (!ITEMSIsA(hWeapon, ITEMTYPE_WEAPON))
	{
		INVENTORYSetActiveWeapon(hInventory, hAddItem, TRUE);
		return;
	}
	if (ITEMSIsA(hWeapon, ITEMTYPE_THROWNPOTION))
	{
		INVENTORYSetActiveWeapon(hInventory, hAddItem, TRUE);
		return;
	}
	INVENTORYSetActiveWeapon(hInventory, hAddItem, FALSE);
}

void __stdcall INVENTORYOfferRemoveDelta(PTINVENTORY hInventory, HUNIT hRemoveItem)
{
	HUNIT hOther;
	int nLoc;

	if (hInventory == NULL)
		return;
	if (UnitGetType(hRemoveItem) != UNIT_ITEM)
		return;
	if (!ITEMSIsA(hRemoveItem, ITEMTYPE_WEAPON))
		return;
	INVENTORYSetActiveWeapon(hInventory, hRemoveItem, FALSE);
	nLoc = ITEMSGetCategory(hRemoveItem);
	if (nLoc == BODYLOC_RARM)
		hOther = INVENTORYGetLocSlot(hInventory, 5);
	else if (nLoc == BODYLOC_LARM)
		hOther = INVENTORYGetLocSlot(hInventory, 4);
	else
		return;
	if (hOther != NULL && ITEMSTestEffectsActive(hOther))
		INVENTORYSetActiveWeapon(hInventory, hOther, TRUE);
}

int __stdcall INVENTORYTestCanEquipSlot(HUNIT hPlayer, PTINVENTORY ptInventory)
{
	HUNIT hItem5, hItem4;

	if (ptInventory == NULL)
		return -1;
	hItem5 = INVENTORYGetWornItem(ptInventory, BODYLOC_LARM);
	hItem4 = INVENTORYGetWornItem(ptInventory, BODYLOC_RARM);
	if (hItem5 != NULL)
	{
		if (hItem4 != NULL)
		{
			if (ITEMSTestOneOrTwoHanded(hPlayer, hItem5) || ITEMSTestOneOrTwoHanded(hPlayer, hItem4))
				return 1;
			if (ITEMSGetTypeTwoHanded(hItem5) || ITEMSGetTypeTwoHanded(hItem4))
				return 2;
		}
		else if (ITEMSGetTypeTwoHanded(hItem5) || ITEMSTestOneOrTwoHanded(hPlayer, hItem5))
			return 2;
	}
	else if (hItem4 != NULL)
	{
		if (ITEMSGetTypeTwoHanded(hItem4))
			return 2;
		if (ITEMSTestOneOrTwoHanded(hPlayer, hItem4))
			return 2;
	}
	return -1;
}

void __stdcall INVENTORYSetOwnerId(PTINVENTORY ptInventory, DWORD dwValue)
{
	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	ptInventory->dwOwnerId = dwValue;
}

DWORD __stdcall INVENTORYGetOwnerId(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return -1;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return -1;
	return ptInventory->dwOwnerId;
}

void __stdcall INVENTORYAppendTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwHire, DWORD dwKind)
{
	struct INVFREECHAINC *ptNode, *ptLast;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	ptLast = ptInventory->ptLastTrackedNode;
#line 4071
	ptNode = (struct INVFREECHAINC *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINC));
	memset(ptNode, 0, sizeof(struct INVFREECHAINC));
	ptNode->dwKind = dwKind;
	ptNode->dwKey = dwKey;
	ptNode->dwHire = dwHire;
	ptNode->ptNext = NULL;
	ptInventory->ptLastTrackedNode = ptNode;
	if (ptInventory->ptFirstTrackedNode == NULL)
		ptInventory->ptFirstTrackedNode = ptNode;
	else
		ptLast->ptNext = ptNode;
	if (ptNode->dwKind != 0)
		ptInventory->nTracked++;
}

BOOL __stdcall INVENTORYRemoveTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwKind)
{
	struct INVFREECHAINC *ptNode, *ptPrev, *ptNext;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	ptPrev = NULL;
	for (ptNode = ptInventory->ptFirstTrackedNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwKey == dwKey && ptNode->dwKind == dwKind)
		{
			ptNext = ptNode->ptNext;
			if (ptPrev == NULL)
			{
				ptInventory->ptFirstTrackedNode = ptNext;
				if (ptNext == NULL)
					ptInventory->ptLastTrackedNode = NULL;
			}
			else
			{
				ptPrev->ptNext = ptNext;
				if (ptNext == NULL)
					ptInventory->ptLastTrackedNode = ptPrev;
			}
			if (ptNode->dwKind != 0)
				ptInventory->nTracked--;
#line 4145
			D2FREEPOOL(ptInventory->pPool, ptNode);
			return TRUE;
		}
		ptPrev = ptNode;
	}
	return FALSE;
}

void * __stdcall INVENTORYGetTrackedListHead(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return NULL;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return NULL;
	return ptInventory->ptFirstTrackedNode;
}

DWORD __stdcall INVENTORYGetTrackedListCount(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return 0;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return 0;
	return ptInventory->nTracked;
}

DWORD __stdcall INVENTORYNodeGetTrackedNext(PTINVLISTNODE ptNode)
{
	if (ptNode == NULL)
		return 0;
	return (DWORD)((struct INVFREECHAINC *)ptNode)->ptNext;
}

HUNIT __stdcall INVENTORYNodeGetTrackedKey(PTINVLISTNODE ptNode)
{
	if (ptNode == NULL)
		return NULL;
	return (HUNIT)((struct INVFREECHAINC *)ptNode)->dwKey;
}

DWORD __stdcall INVENTORYNodeGetTrackedData(PTINVLISTNODE ptNode)
{
	if (ptNode == NULL)
		return 0;
	return ((struct INVFREECHAINC *)ptNode)->dwHire;
}

DWORD __stdcall INVENTORYNodeGetTrackedFlag(PTINVLISTNODE ptNode)
{
	if (ptNode == NULL)
		return 0;
	return ((struct INVFREECHAINC *)ptNode)->dwKind;
}

DWORD gadwItemGfxCodes[310] =
{
	0, 544500076, 543450477, 544831080, 544235875, 544238451, 544042088, 543975526,
	544041063, 544109155, 543912813, 543518819, 543911011, 543321970, 543782257, 543253868,
	543255656, 544568435, 543649394, 543974259, 544106595, 544436834, 543977587, 544500848,
	543452262, 543716455, 543978854, 543389026, 543650412, 544500075, 544698228, 543975276,
	543975277, 543975272, 544498284, 544498285, 544498280, 543973996, 543973997, 543973992,
	544041058, 543716194, 543912051, 540107375, 540172911, 540238447, 540303983, 540369519,
	540108142, 540173678, 540239214, 540304750, 540370286, 540111460, 540176996, 540242532,
	540308068, 540373604, 543452791, 544110457, 544110434, 543321187, 544760168, 543454067,
	544039795, 543383917, 543520865, 543386726, 543454060, 543255654, 544040040, 544041079,
	544436835, 544435302, 543977575, 544436327, 543977583, 544436335, 544368484, 540226404,
	540226407, 544368996, 544629098, 544631911, 543975792, 544042083, 543454055, 544370803,
	543781492, 543910256, 544370803, 544694899, 544694892, 543318643, 543318636, 544502643,
	544502636, 544502627, 544502626, 544760172, 544826227, 544762215, 544765026, 543973736,
	544563565, 544760176, 543973736, 543324264, 543324268, 544760180, 543387763, 544367219,
	544502637, 544236403, 544043111, 544043119, 543583092, 543452258, 543454050, 544699234,
	544434226, 544109154, 544694888, 544694883, 543324019, 543324012, 544502647, 544760162,
	544366946, 544760167, 543324274, 543324269, 544498298, 544366945, 544240748, 543976819,
	544437351, 544633185, 544633187, 543974006, 543974004, 543975286, 543975284, 544498294,
	544498292, 543321190, 543780973, 543973730, 543647084, 544500849, 544760114, 544760183,
	544110439, 543255911, 543454071, 544434535, 543452258, 543583074, 544240499, 544240500,
	543518835, 544567158, 543388535, 543781483, 544501875, 543388519, 544240503, 544502632,
	543585133, 543712872, 543254585, 544760121, 543240761, 544238905, 543258425, 543255609,
	543253049, 544498233, 543254329, 543778617, 544110393, 544700729, 544694841, 544696121,
	543974201, 543388473, 544436537, 544438073, 544240441, 543255865, 544501049, 543974969,
	543717177, 540634425, 544040761, 544437049, 544043833, 543322937, 543385145, 544367417,
	544432697, 544435257, 543455033, 543699513, 544039737, 544433977, 540631609, 543319609,
	543450937, 543646777, 543777849, 544369465, 543973945, 543913017, 543257657, 543908409,
	540566073, 543255097, 543780921, 540635961, 543975225, 544437305, 544371513, 544371769,
	544367161, 544502585, 540635193, 540500537, 544175673, 540570425, 543256633, 540633145,
	543389497, 544437048, 544435256, 544432952, 544432696, 544438072, 543322936, 543320120,
	543321144, 543318840, 540570424, 540568632, 544699192, 544697400, 544762936, 544763192,
	544761912, 544764472, 544371819, 543586401, 544697443, 544369523, 544366905, 543586361,
	544697401, 544371001, 544235896, 544238456, 544042104, 543975544, 544041080, 544109176,
	543912824, 543782264, 543253880, 543255672, 544568440, 543649400, 543974264, 544106616,
	544436856, 543977592, 544500856, 543452280, 543716472, 543978872, 544366968, 544240760,
	543389048, 543976824, 543650424, 544500088, 544698232, 544437368, 543648888, 543651448,
	543649144, 543650936, 543647864, 543321208, 543323768, 543321464, 543323256, 543320184,
	543321210, 543323770, 543321466, 543323258, 543320186, 540633208, 543716216, 543912056,
	540108401, 540173937, 540043619, 540109155, 540174691, 540240227
};
DWORD gdwItemGfxCodeCount = 310;

struct ITEMSTATSDATATBLDESC
{
	int			nSize;
	PTITEMSTXT	ptItemStats;
};

struct ITEMGFXCODE
{
	DWORD	dwCode;
	int		eType;
};

static ITEMGFXCODE sgtOldItemGfxCodes[283] =
{
	{ 0, 1 }, { 544500076, 1 }, { 543450477, 1 }, { 544831080, 1 }, { 544235875, 37 }, { 544238451, 37 },
	{ 544042088, 37 }, { 543975526, 37 }, { 544041063, 37 }, { 544109155, 37 }, { 543912813, 37 }, { 543518819, 3 },
	{ 543911011, 3 }, { 543321970, 3 }, { 543782257, 3 }, { 543253868, 3 }, { 543255656, 3 }, { 544568435, 3 },
	{ 543649394, 3 }, { 543974259, 3 }, { 544106595, 3 }, { 544436834, 3 }, { 543977587, 3 }, { 544500848, 3 },
	{ 543452262, 3 }, { 543716455, 3 }, { 543978854, 3 }, { 543389026, 2 }, { 543650412, 2 }, { 544500075, 2 },
	{ 544698228, 2 }, { 543975276, 16 }, { 543975277, 16 }, { 543975272, 16 }, { 544498284, 15 }, { 544498285, 15 },
	{ 544498280, 15 }, { 543973996, 19 }, { 543973997, 19 }, { 543973992, 19 }, { 544041058, 37 }, { 543716194, 2 },
	{ 543912051, 2 }, { 543452791, 25 }, { 544110457, 25 }, { 544110434, 25 }, { 543321187, 29 }, { 544760168, 43 },
	{ 543454067, 30 }, { 544039795, 30 }, { 543383917, 36 }, { 543520865, 28 }, { 543386726, 30 }, { 543454060, 30 },
	{ 543255654, 36 }, { 544040040, 31 }, { 544041079, 31 }, { 544436835, 30 }, { 544435302, 30 }, { 543977575, 38 },
	{ 544436327, 38 }, { 543977583, 38 }, { 544436335, 38 }, { 544368484, 32 }, { 540226404, 32 }, { 540226407, 32 },
	{ 544368996, 32 }, { 544629098, 33 }, { 544631911, 33 }, { 543975792, 33 }, { 544042083, 30 }, { 543454055, 30 },
	{ 544370803, 33 }, { 543781492, 33 }, { 543910256, 33 }, { 544370803, 33 }, { 544694899, 27 }, { 544694892, 27 },
	{ 543318643, 27 }, { 543318636, 27 }, { 544502643, 26 }, { 544502636, 26 }, { 544502627, 26 }, { 544502626, 26 },
	{ 544760172, 28 }, { 544826227, 34 }, { 544762215, 28 }, { 544765026, 28 }, { 543973736, 34 }, { 544563565, 31 },
	{ 544760176, 34 }, { 543973736, 34 }, { 543324264, 35 }, { 543324268, 35 }, { 544760180, 43 }, { 543387763, 29 },
	{ 544367219, 30 }, { 544502637, 36 }, { 544236403, 24 }, { 544043111, 38 }, { 544043119, 38 }, { 543583092, 42 },
	{ 543452258, 32 }, { 543454050, 30 }, { 544699234, 30 }, { 544434226, 30 }, { 544109154, 33 }, { 544694888, 27 },
	{ 544694883, 27 }, { 543324019, 27 }, { 543324012, 27 }, { 544502647, 26 }, { 544760162, 28 }, { 544366946, 34 },
	{ 544760167, 28 }, { 543324274, 35 }, { 543324269, 35 }, { 544498298, 1 }, { 544366945, 3 }, { 544240748, 3 },
	{ 543976819, 2 }, { 544437351, 3 }, { 544633185, 40 }, { 544633187, 40 }, { 543974006, 19 }, { 543974004, 19 },
	{ 543975286, 16 }, { 543975284, 16 }, { 544498294, 15 }, { 544498292, 15 }, { 543321190, 30 }, { 543780973, 28 },
	{ 543973730, 43 }, { 543647084, 29 }, { 544500849, 3 }, { 544760114, 28 }, { 544760183, 28 }, { 544110439, 36 },
	{ 543255911, 36 }, { 543454071, 30 }, { 544434535, 30 }, { 543452258, 32 }, { 543583074, 32 }, { 544240499, 33 },
	{ 544240500, 33 }, { 543518835, 33 }, { 544567158, 34 }, { 543388535, 34 }, { 543781483, 32 }, { 544501875, 33 },
	{ 543388519, 24 }, { 544240503, 24 }, { 544502632, 26 }, { 543585133, 26 }, { 543712872, 36 }, { 543254585, 28 },
	{ 544760121, 28 }, { 543240761, 28 }, { 544238905, 28 }, { 543258425, 28 }, { 543255609, 28 }, { 543253049, 28 },
	{ 544498233, 28 }, { 543254329, 28 }, { 543778617, 28 }, { 544110393, 25 }, { 544700729, 25 }, { 544694841, 25 },
	{ 544696121, 25 }, { 543974201, 36 }, { 543388473, 24 }, { 544436537, 24 }, { 544438073, 24 }, { 544240441, 36 },
	{ 543255865, 36 }, { 544501049, 36 }, { 543974969, 36 }, { 543717177, 36 }, { 540634425, 36 }, { 544040761, 36 },
	{ 544437049, 30 }, { 544043833, 30 }, { 543322937, 30 }, { 543385145, 30 }, { 544367417, 30 }, { 544432697, 30 },
	{ 544435257, 30 }, { 543455033, 30 }, { 543699513, 30 }, { 544039737, 30 }, { 544433977, 30 }, { 540631609, 30 },
	{ 543319609, 30 }, { 543450937, 30 }, { 543646777, 32 }, { 543777849, 32 }, { 544369465, 32 }, { 543973945, 32 },
	{ 543913017, 42 }, { 543257657, 43 }, { 543908409, 42 }, { 540566073, 43 }, { 543255097, 33 }, { 543780921, 33 },
	{ 540635961, 33 }, { 543975225, 33 }, { 544437305, 33 }, { 544371513, 33 }, { 544371769, 33 }, { 544367161, 33 },
	{ 544502585, 33 }, { 540635193, 33 }, { 540500537, 34 }, { 544175673, 34 }, { 540570425, 34 }, { 543256633, 34 },
	{ 540633145, 34 }, { 543389497, 34 }, { 544437048, 26 }, { 544435256, 26 }, { 544432952, 26 }, { 544432696, 26 },
	{ 544438072, 26 }, { 543322936, 27 }, { 543320120, 27 }, { 543321144, 27 }, { 543318840, 27 }, { 540570424, 27 },
	{ 540568632, 27 }, { 544699192, 27 }, { 544697400, 27 }, { 544762936, 35 }, { 544763192, 35 }, { 544761912, 35 },
	{ 544764472, 35 }, { 544235896, 37 }, { 544238456, 37 }, { 544042104, 37 }, { 543975544, 37 }, { 544041080, 37 },
	{ 544109176, 37 }, { 543912824, 37 }, { 543782264, 3 }, { 543253880, 3 }, { 543255672, 3 }, { 544568440, 3 },
	{ 543649400, 3 }, { 543974264, 3 }, { 544106616, 3 }, { 544436856, 3 }, { 543977592, 3 }, { 544500856, 3 },
	{ 543452280, 3 }, { 543716472, 3 }, { 543978872, 3 }, { 544366968, 3 }, { 544240760, 3 }, { 543389048, 2 },
	{ 543976824, 2 }, { 543650424, 2 }, { 544500088, 2 }, { 544698232, 2 }, { 544437368, 2 }, { 543648888, 16 },
	{ 543651448, 16 }, { 543649144, 16 }, { 543650936, 16 }, { 543647864, 16 }, { 543321208, 15 }, { 543323768, 15 },
	{ 543321464, 15 }, { 543323256, 15 }, { 543320184, 15 }, { 543321210, 19 }, { 543323770, 19 }, { 543321466, 19 },
	{ 543323258, 19 }, { 543320186, 19 }, { 540633208, 37 }, { 543716216, 2 }, { 543912056, 2 }, { 540108401, 36 },
	{ 540173937, 36 }
};
DWORD gdwOldItemGfxCodeCount = 283;

static ITEMGFXCODE sgtItemGfxCodes[255];
static int sgnItemGfxCodes = 0;
static BOOL sgfItemGfxCodesReady = FALSE;

static __inline void INVENTORYInitItemGfxCodes()
{
	ITEMSTATSDATATBLDESC *ptDesc;
	PTITEMSTXT ptItem;
	DWORD dwCode;
	BOOL fAdd;
	int nNext;
	BOOL fFound;
	int i, j;

	if (!sgfItemGfxCodesReady)
	{
		sgfItemGfxCodesReady = TRUE;
		memset(sgtItemGfxCodes, 0, sizeof(sgtItemGfxCodes));
		ptDesc = ItemTblsGetItemStatsDesc();
		sgtItemGfxCodes[1].dwCode = 544500076;
		sgtItemGfxCodes[1].eType = 3;
		sgtItemGfxCodes[2].dwCode = 543450477;
		sgtItemGfxCodes[2].eType = 3;
		sgtItemGfxCodes[3].dwCode = 544831080;
		sgtItemGfxCodes[3].eType = 3;
		nNext = 4;
		for (i = 0; i < ptDesc->nSize; i++)
		{
			ptItem = &ptDesc->ptItemStats[i];
			if (ptItem->alternategfx != 0)
				dwCode = ptItem->alternategfx;
			else
				dwCode = ptItem->code;
			fAdd = TRUE;
			if (!(ITEMSTypeIsA(ptItem->type, ITEMTYPE_WEAPON) || ITEMSTypeIsA(ptItem->type, ITEMTYPE_BODYARMOR) || ITEMSTypeIsA(ptItem->type, ITEMTYPE_ANYSHIELD) || ITEMSTypeIsA(ptItem->type, ITEMTYPE_HELM)) || ITEMSTypeIsA(ptItem->type, ITEMTYPE_CIRCLET))
				fAdd = FALSE;
			fFound = FALSE;
			for (j = 0; j < nNext; j++)
			{
				if (sgtItemGfxCodes[j].dwCode == dwCode)
				{
					fFound = TRUE;
					break;
				}
			}
			if (!fFound && fAdd == TRUE)
			{
				j = nNext;
				while (ITEMSTypeIsA(sgtOldItemGfxCodes[j].eType, ITEMTYPE_WEAPON) && ITEMSTypeIsA(ptItem->type, ITEMTYPE_WEAPON) || ITEMSTypeIsA(sgtOldItemGfxCodes[j].eType, ITEMTYPE_ARMOR) && ITEMSTypeIsA(ptItem->type, ITEMTYPE_ARMOR) || sgtItemGfxCodes[j].dwCode)
					j++;
				if (j >= (int)arrsize(sgtItemGfxCodes))
					j = nNext;
				sgtItemGfxCodes[j].dwCode = dwCode;
				sgtItemGfxCodes[j].eType = ptItem->type;
				if (nNext == j)
					nNext++;
			}
		}
		sgnItemGfxCodes = arrsize(sgtItemGfxCodes);
	}
}

static DWORD INVENTORYGetItemGfxIndex(DWORD dwAltCode, DWORD dwCode)
{
	DWORD i;

	INVENTORYInitItemGfxCodes();
	for (i = 1; i < arrsize(sgtItemGfxCodes); i++)
	{
		if (sgtItemGfxCodes[i].dwCode == dwAltCode || sgtItemGfxCodes[i].dwCode == dwCode)
			return i;
	}
	return 0;
}

static void __fastcall INVENTORYWriteSaveHeaderWeapon(HUNIT hUnit, BYTE *pbGfx, BYTE *pbColors, HUNIT hItem);

static void INVENTORYGetItemArmTypes(HUNIT hItem, BYTE *pbArmTypes)
{
	PTITEMSTXT ptStats;
	BYTE *pbSrc;
	int i;

	if (hItem != NULL)
	{
		ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 4635
		D2ASSERT(ptStats);
		pbSrc = &ptStats->rArm;
		for (i = 0; i < 6; i++)
			pbArmTypes[i] = pbSrc[i];
	}
	else
	{
		for (i = 0; i < 6; i++)
			pbArmTypes[i] = 0;
	}
}

static __inline void INVENTORYWriteSaveHeaderBodyItem(HUNIT hUnit, BYTE *pbGfx, BYTE *pbColors, HUNIT hItem)
{
	PTINVENTORY ptInventory;
	HUNIT hLoc5, hLoc6;
	PTITEMSTXT ptItemStats;
	BYTE bSlot;
	int nIndex;
	BYTE *pbByte;

	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return;
	hLoc5 = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_LARM);
	hLoc6 = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_RRING);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 5129
	D2ASSERT(ptItemStats);
	bSlot = ITEMSGetTypeComponent(hItem);
	nIndex = INVENTORYGetItemGfxIndex(ptItemStats->alternategfx, ptItemStats->code);
	if (nIndex == 0)
	{
		if (bSlot < 16)
		{
			pbGfx[bSlot] = 255;
			pbColors[bSlot] = 255;
		}
		return;
	}
	if (hItem == hLoc5)
		bSlot = 5;
	else if (hItem == hLoc6)
		bSlot = 6;
	else if (bSlot >= 16)
		return;
	pbGfx[bSlot] = (BYTE)nIndex;
	INVENTORYWriteSaveHeaderWeapon(hUnit, pbGfx, pbColors, hItem);
	pbByte = &pbColors[bSlot];
	if (ITEMSGetColorTransform(hUnit, hItem, pbByte, 0) == NULL)
		*pbByte = 255;
	else
		(*pbByte)++;
}

void __stdcall INVENTORYWriteSaveHeaderItems(HUNIT hUnit, BYTE *pbGfx, BYTE *pbColors)
{
	PTINVENTORY ptInventory;
	HUNIT hItem;
	PTITEMSTXT ptItemStats;
	BYTE bCategory;
	BYTE abArmTypes[6];
	DWORD i;
	int nArmType;
	PTTOKENTXT ptArmType;
	int nIndex;
	BYTE *pbByte;

	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return;
	for (hItem = ptInventory->ptFirstItem; hItem != NULL; hItem = INVENTORYNodeGetNext(hItem))
	{
		if (UnitGetType(hItem) != UNIT_ITEM || hItem->dwMode != ITEMMODE_EQUIPPED)
			continue;
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 5187
		D2ASSERT(ptItemStats);
		bCategory = ITEMSGetCategory(hItem);
		if (bCategory == 1 || bCategory == 4 || bCategory == 5)
		{
			if (ITEMSTypeIsA(ptItemStats->type, 75))
				continue;
			INVENTORYWriteSaveHeaderBodyItem(hUnit, pbGfx, pbColors, hItem);
			continue;
		}
		if (bCategory != 3)
			continue;
		INVENTORYGetItemArmTypes(hItem, abArmTypes);
		for (i = 0; i < 16; i++)
		{
			if (!COMPOSITTestSlotMember(i))
				continue;
			nArmType = COMPOSITGetComponentByte(i, abArmTypes);
			ptArmType = TokTblsGetArmor(nArmType);
			nIndex = 0;
			if (UnitGetClass(hItem) > 0)
				nIndex = INVENTORYGetItemGfxIndex(ptArmType->token, ptArmType->token);
			if (nIndex != 0)
			{
				if (i < 16)
				{
				pbGfx[i] = (BYTE)nIndex;
				pbByte = &pbColors[i];
				if (ITEMSGetColorTransform(hUnit, hItem, pbByte, 0) == NULL)
					*pbByte = 255;
				else
					(*pbByte)++;
				}
			}
			else if (i < 16)
			{
				pbGfx[i] = 255;
				pbColors[i] = 255;
			}
		}
	}
}

static void __fastcall INVENTORYWriteSaveHeaderWeapon(HUNIT hUnit, BYTE *pbGfx, BYTE *pbColors, HUNIT hItem)
{
	PTINVENTORY ptInventory;
	DWORD dwOut;
	DWORD dwCode;
	BYTE bCategory;
	BYTE bSlot;
	HUNIT hLoc5;
	PTITEMSTXT ptStats;
	DWORD dwLoc5Code;
	int nIndex;

#line 5040
	D2ASSERT(hUnit);
#line 5041
	D2ASSERT(hItem);
	bCategory = ITEMSGetCategory(hItem);
	if (bCategory != 4 && bCategory != 5)
		return;
	ptInventory = hUnit->ptInventory;
	dwCode = COMPOSITGetUnitWeaponClass(hUnit, ptInventory, &dwOut, -1, 1);
	bSlot = ITEMSGetTypeComponent(hItem);
	if (dwCode == 544694904)
	{
		if (bSlot != 5 && bSlot != 6)
			return;
		if (ptInventory == NULL)
			return;
		hLoc5 = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_LARM);
		if (hLoc5 != NULL)
		{
			dwLoc5Code = UnitGetClass(hLoc5);
			ptStats = ItemTblsGetItemStats(dwLoc5Code);
#line 5068
			D2ASSERT(ptStats);
			nIndex = INVENTORYGetItemGfxIndex(ptStats->alternategfx, ptStats->code);
			if (nIndex <= 0)
			{
				pbGfx[6] = 255;
				pbColors[6] = 255;
			}
			else
				pbGfx[6] = (BYTE)nIndex;
		}
	}
	else if (dwCode == 544698210 && bSlot == 6)
	{
		int nItem;

		ptStats = ItemTblsFindItemByCode(1953065984, &nItem);
		if (ptStats != NULL)
		{
			nIndex = INVENTORYGetItemGfxIndex(ptStats->alternategfx, ptStats->code);
			if (nIndex == 0)
			{
				pbGfx[5] = 255;
				pbColors[5] = 255;
			}
			else
				pbGfx[5] = (BYTE)nIndex;
		}
	}
}

void __stdcall INVENTORYFreeTrackedList(PTINVENTORY ptInventory) /* FIT: uncalled, linked out; chosen for the fold order, no witness in 1.10; text of 1.03 - 1.06b, there in front of INVENTORYGetTrackedListCount */
{
	struct INVFREECHAINC *ptNode;
	struct INVFREECHAINC *ptNext;

	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstTrackedNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstTrackedNode = NULL;
	ptInventory->ptLastTrackedNode = NULL;
}

void __stdcall INVENTORYNothing(DWORD dwUnused1, DWORD dwUnused2)
{
}

static BOOL INVENTORYTestHandsCompatible(HUNIT hUnit, HUNIT hItem, HUNIT hOther)
{
	if (hItem == NULL || hOther == NULL)
		return TRUE;
	if (ITEMSGetShoots(hItem) && ITEMSIsA(hOther, ITEMSGetShoots(hItem)))
		return TRUE;
	if (ITEMSGetShoots(hOther) && ITEMSIsA(hItem, ITEMSGetShoots(hOther)))
		return TRUE;
	if (ITEMSGetQuiver(hItem) || ITEMSGetQuiver(hOther))
		return FALSE;
	if (ITEMSGetTypeTwoHanded(hItem) && !ITEMSTestOneOrTwoHanded(hUnit, hItem))
		return FALSE;
	if (ITEMSGetTypeTwoHanded(hOther) && !ITEMSTestOneOrTwoHanded(hUnit, hOther))
		return FALSE;
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON) && ITEMSIsA(hOther, ITEMTYPE_WEAPON))
	{
		if (UnitGetType(hUnit) == UNIT_MONSTER)
		{
			switch (MonStatsCheckClass(UnitGetClass(hUnit)))
			{
			case 417:
			case 418:
				if (ITEMSIsA(hItem, ITEMTYPE_HANDTOHAND) && ITEMSIsA(hOther, ITEMTYPE_HANDTOHAND))
					return TRUE;
				break;
			case 540:
			case 541:
			case 542:
				return TRUE;
			}
			return FALSE;
		}
		if (UnitGetType(hUnit) != UNIT_PLAYER)
			return FALSE;
		if (UnitGetClass(hUnit) == 4)
			return TRUE;
		if (UnitGetClass(hUnit) == 6 && ITEMSIsA(hItem, ITEMTYPE_HANDTOHAND) && ITEMSIsA(hOther, ITEMTYPE_HANDTOHAND))
			return TRUE;
		return FALSE;
	}
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ITEMSIsA(hOther, ITEMTYPE_WEAPON))
		return TRUE;
	return FALSE;
}

static int __fastcall INVENTORYTestHandPlace(HUNIT hUnit, int nLoc, int nOtherLoc, HUNIT hItem, HUNIT hCur, HUNIT hOther, BOOL fNoFitTest)
{
	PTINVENTORY ptInventory;

	ptInventory = hUnit->ptInventory;
	if (hItem != NULL)
	{
		if (hCur != NULL)
		{
			if (ITEMSTestCanStack(hCur, hItem))
				return 6;
			if (INVENTORYTestHandsCompatible(hUnit, hItem, hOther))
				return 5;
			else
			{
				int nRecord, nX, nY;
				HUNIT hMove;

				nRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
				hMove = INVENTORYGetLocSlot(ptInventory, nOtherLoc);
				if (hMove != NULL && INVENTORYFindFreeSpace(ptInventory, hMove, nRecord, &nX, &nY, 0))
					return 7;
			}
			return 0;
		}
		if (hOther != NULL)
			return INVENTORYTestHandsCompatible(hUnit, hItem, hOther) ? 1 : 2;
		return 1;
	}
	if (hCur != NULL)
		return 3;
	if (hOther != NULL && ITEMSGetTypeTwoHanded(hOther))
		return 4;
	return 0;
}

int __stdcall INVENTORYTestBodyLocPlace(HUNIT hUnit, int nLoc, HUNIT hItem, BOOL fNoFitTest)
{
	PTINVENTORY ptInventory;
	HUNIT hCur, hOther;
	int nOtherLoc;
	int nResult;

	if (hUnit == NULL)
		return 0;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return 0;
	if (hItem != NULL)
	{
		if (!ITEMSTestTypeBodyLocEqual(hItem, nLoc))
			return 0;
		if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, TRUE, NULL, NULL, NULL))
			return 0;
	}
	switch (nLoc)
	{
	case 0:
		return 0;
	case BODYLOC_RARM:
	case BODYLOC_LARM:
		nOtherLoc = nLoc == BODYLOC_LARM ? 4 : 5;
		hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
		hOther = INVENTORYGetLocSlot(ptInventory, nOtherLoc);
		return INVENTORYTestHandPlace(hUnit, nLoc, nOtherLoc, hItem, hCur, hOther, fNoFitTest);
	case BODYLOC_RARM_SWITCH:
	case BODYLOC_LARM_SWITCH:
		nOtherLoc = nLoc == BODYLOC_LARM_SWITCH ? 11 : 12;
		hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
		hOther = INVENTORYGetLocSlot(ptInventory, nOtherLoc);
		return INVENTORYTestHandPlace(hUnit, nLoc, nOtherLoc, hItem, hCur, hOther, fNoFitTest);
	default:
		hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
		if (hItem != NULL)
			nResult = hCur != NULL ? 5 : 1;
		else
			nResult = hCur != NULL ? 3 : 0;
		return nResult;
	}
}

PTINVLISTNODE __stdcall INVENTORYNodeGetNext(PTINVLISTNODE ptNode)
{
	HUNIT hItem;
	PTINVITEMNODE ptItemNode;

	hItem = ptNode;
	if (hItem == NULL)
		return NULL;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return NULL;
	ptItemNode = INVENTORYItemGetNode(hItem);
	if (ptItemNode == NULL)
		return NULL;
	return ptItemNode->ptNext;
}

HUNIT __stdcall INVENTORYNodeGetKeyA(PTINVLISTNODE ptNode)
{
	HUNIT hItem;

	hItem = ptNode;
	if (hItem == NULL)
		return NULL;
	return UnitGetType(hItem) != UNIT_ITEM ? NULL : hItem;
}

DWORD __stdcall INVENTORYNodeGetItemId(PTINVLISTNODE ptNode)
{
	HUNIT hItem;

	hItem = ptNode;
	if (hItem == NULL)
		return 0;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	return UnitGetId(hItem);
}

DWORD __stdcall INVENTORYNodeGetCategory(PTINVLISTNODE ptNode)
{
	HUNIT hItem;
	PTINVITEMNODE ptItemNode;

	hItem = ptNode;
	if (hItem == NULL)
		return 0;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	ptItemNode = INVENTORYItemGetNode(hItem);
	if (ptItemNode == NULL)
		return 0;
	return ptItemNode->nCategory;
}

void __stdcall INVENTORYNodeSetAcceptedIfWeapon(PTINVLISTNODE ptNode, DWORD dwValue)
{
}

DWORD __stdcall INVENTORYNodeGetAccepted(PTINVLISTNODE ptNode)
{
	return 0;
}

PTINVLISTNODE __stdcall INVENTORYListFindNode(void *ptContainer, HUNIT hItem)
{
	PTINVITEMNODE ptNode;

	if (ptContainer == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return NULL;
	ptNode = INVENTORYItemGetNode(hItem);
	if (ptNode == NULL)
		return NULL;
	return ptContainer != ptNode->ptInventory ? NULL : hItem;
}

BOOL __stdcall INVENTORYSoftReset(PTINVENTORY ptInventory)
{
	if (ptInventory == NULL)
		return FALSE;
	if (ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	ptInventory->ptCursorItem = NULL;
	ptInventory->dwWeaponItemId = -1;
	while (ptInventory->ptFirstItem != NULL)
	{
		if (!INVENTORYUnlinkItem(ptInventory->ptFirstItem))
			return FALSE;
	}
	return TRUE;
}

static BOOL INVENTORYMarkUnitItems(PTINVENTORY ptInventory, HUNIT hUnit)
{
	PTINVENTORY ptUnitInventory;
	PTINVENTORYGRID ptGrid, ptUnitGrid;
	INVGRIDTXT tGrid;
	int nRecord;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	nRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
	InvTblsGetGrid(nRecord, 0, &tGrid);
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_PAGES, &tGrid);
	if (ptGrid == NULL)
		return FALSE;
	ptUnitInventory = hUnit->ptInventory;
	if (ptUnitInventory == NULL || ptUnitInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	ptUnitGrid = INVENTORYGetGrid(ptUnitInventory, INVGRID_PAGES, &tGrid);
	if (ptUnitGrid == NULL)
		return FALSE;
	if (ptUnitGrid->bCols <= 0 || ptUnitGrid->bRows <= 0 || ptUnitGrid->bCols != ptGrid->bCols || ptUnitGrid->bRows != ptGrid->bRows)
		return FALSE;
	if (ptUnitGrid->pptCells == NULL || ptGrid->pptCells == NULL)
		return FALSE;
	memcpy(ptGrid->pptCells, ptUnitGrid->pptCells, ptUnitGrid->bRows * ptUnitGrid->bCols * sizeof(HUNIT));
	return TRUE;
}

static BOOL INVENTORYMarkTradeItem(HUNIT hUnit, HUNIT hItem, PTINVENTORY ptInventory)
{
	PTINVENTORYGRID ptGrid;
	INVGRIDTXT tGrid;
	int nRecord;
	int nX, nY;
	BYTE bWidth, bHeight;
	int x, y;

	if (ptInventory == NULL || ptInventory->dwMagic != INVENTORY_MAGIC)
		return FALSE;
	nRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
	InvTblsGetGrid(nRecord, 0, &tGrid);
	ptGrid = INVENTORYGetGrid(ptInventory, INVGRID_PAGES, &tGrid);
	if (ptGrid == NULL)
		return FALSE;
	if (!INVENTORYFindFreeSpace(ptInventory, hItem, nRecord, &nX, &nY, 0))
		return FALSE;
#line 5842
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth == 0 || bHeight == 0 || nX < 0 || nX + bWidth > ptGrid->bCols || nY < 0 || nY + bHeight > ptGrid->bRows)
		return FALSE;
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
			ptGrid->pptCells[y * ptGrid->bCols + x] = (HUNIT)-1;
	}
	return TRUE;
}

static __inline BOOL INVENTORYTradeFits(HUNIT hUnit, PTINVENTORY ptInventory, HUNIT hFrom)
{
	PTINVLISTNODE ptNode, ptNext;
	HUNIT hItem;

	for (ptNode = INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode != NULL; ptNode = ptNext)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == 2 && !INVENTORYMarkTradeItem(hUnit, hItem, ptInventory))
			return FALSE;
	}
	return TRUE;
}

BOOL __stdcall INVENTORYTestTradeSpace(struct D2POOLSYSTEM *pPool, HUNIT hUnit1, HUNIT hUnit2, BOOL *pfFirstFits)
{
	PTINVENTORY ptInventory1, ptInventory2;
	BOOL fFits;

	fFits = FALSE;
	ptInventory1 = INVENTORYCreate(pPool, NULL);
	ptInventory2 = INVENTORYCreate(pPool, NULL);
	if (ptInventory1 != NULL && ptInventory2 != NULL && INVENTORYMarkUnitItems(ptInventory1, hUnit1) && INVENTORYMarkUnitItems(ptInventory2, hUnit2))
	{
		if (!INVENTORYTradeFits(hUnit2, ptInventory2, hUnit1))
		{
			if (pfFirstFits != NULL)
				*pfFirstFits = FALSE;
		}
		else if (!INVENTORYTradeFits(hUnit1, ptInventory1, hUnit2))
		{
			if (pfFirstFits != NULL)
				*pfFirstFits = TRUE;
		}
		else
		{
			fFits = TRUE;
		}
	}
	INVENTORYDestroy(ptInventory1);
	INVENTORYDestroy(ptInventory2);
	return fFits;
}
