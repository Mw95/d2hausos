#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\SaveLoad\\saveload.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
#include "FogImports.h"
#include "../DATATBLS/DataTbls.h"

#define ITEMSAVE_TAG		19786
#define ITEMSAVE_PACKED		25
#define ITEMSAVE_BUFFER		64
#define ITEMSAVE_FLAG_NEW	1048576
#define ITEMSAVE_FLAG_COMPACT	2097152
#define ITEMSAVE_EAR_CODE	544366949

DWORD __stdcall ItemTblsGetItemIndex(int nIndex);

#pragma pack(push, 1)
struct ITEMSAVE
{
 	BYTE		bLocation;
 	BYTE		bNumItemsAttached;
 	int			nLevelId;
 	DWORD		nId;
 	BYTE		bMode;
 	BYTE		bSpecMods;
        DWORD           nValue;
 	DWORD		dwDurability;
 	DWORD		dwMaxDurability;
 	DWORD		dwX;
 	DWORD		dwY;
 	int			nModClass;
 	DWORD		dwFlags;
 	DWORD		dwInitSeed;
 	DWORD		dwItemSeed;
 	BYTE		bPage;
 	BYTE		bEarLevel;
 	char		szPlayerName[16];
 	WORD		wVersion;
 	DWORD		dwItemCode;
};
#pragma pack(pop)
typedef struct ITEMSAVE ITEMSAVE, *PTITEMSAVE;

struct BITBUFFER
{
 	BYTE		*pbData;
 	int			nLength;
 	int			nCurByte;
 	int			nCurBit;
};
typedef struct BITBUFFER BITBUFFER;

int __stdcall ITEMSPackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, BOOL fSocketed, BOOL fBrief);

PTITEMSAVE __stdcall ItemSaveGet(PTITEMSAVE ptItemSave, HUNIT hItem)
{
	ITEMSAVE tItemSave;
	DWORD dwNode;
	DWORD dwInventory;
	int nQuantity;

	memset(&tItemSave, 0, sizeof(ITEMSAVE));
	tItemSave.bLocation = D2CommonITEMSGetCategory(hItem);
	if (D2CommonITEMSGetTypeHasInv(hItem))
	{
		dwInventory = hItem->ptInventory;
		dwNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(dwInventory);
		if (dwNode)
		{
			do
			{
				tItemSave.bNumItemsAttached++;
				dwNode = D2CommonINVENTORYNodeGetNext(dwNode);
			} while (dwNode);
		}
	}
	tItemSave.wVersion = ITEMSDataGetVersion(hItem);
	tItemSave.dwItemCode = D2CommonITEMSGetTypeCode(hItem);
	tItemSave.nLevelId = (int)D2CommonITEMSGetLevelId(hItem);
	tItemSave.nId = hItem->dwClassId;
	tItemSave.bMode = (BYTE)hItem->dwMode;
	tItemSave.bSpecMods = (BYTE)D2CommonITEMSDataGetModType(hItem);
#line 154
	if (D2CommonITEMSGetType(hItem) == 4)
#line 79
		tItemSave.nValue = D2CommonStatsUnitGetValue(hItem, 14);
	else
	{
		nQuantity = D2CommonStatsUnitGetValue(hItem, 70);
#line 158
		D2ASSERT(nQuantity >= 0);
		tItemSave.nValue = nQuantity;
	}
	tItemSave.dwDurability = D2CommonStatsUnitGetValue(hItem, 72);
	tItemSave.dwMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
	tItemSave.dwX = D2CommonUnitGetX(hItem);
	tItemSave.dwY = D2CommonUnitGetY(hItem);
	tItemSave.nModClass = (int)D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	tItemSave.dwInitSeed = hItem->dwInitSeed;
	tItemSave.dwItemSeed = D2CommonITEMSGetItemSeedValue(hItem);
	tItemSave.dwFlags = D2CommonITEMSDataGetFlags(hItem);
	tItemSave.bPage = D2CommonITEMSDataGetPage(hItem);
#line 172
	if (D2CommonITEMSGetType(hItem) == 7)
#line 172
	{
		strcpy(tItemSave.szPlayerName, D2CommonITEMSGetNameBuffer(hItem));
		tItemSave.bEarLevel = D2CommonITEMSDataGetEarLevel(hItem);
	}
	*ptItemSave = tItemSave;
	return ptItemSave;
}

static int ItemSaveCountItems(PTINVENTORY hInventory)
{
	int nCount;
	DWORD dwNode;
	HUNIT hItem;

	nCount = 0;
	if (hInventory == NULL)
		return 0;
	hItem = (HUNIT)D2CommonINVENTORYGetCursorItem(hInventory);
	if (hItem != NULL && !(hItem->dwFlags & 32768))
		nCount = 1;
	for (dwNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
	{
		hItem = (HUNIT)D2CommonINVENTORYNodeGetKeyA(dwNode);
#line 292
		D2ASSERT(hItem);
		if (!(hItem->dwFlags & 32768))
			nCount++;
	}
	return nCount;
}

static int ItemSavePackItem(HUNIT hItem, BYTE *pbBuffer, int nSize)
{
	if (hItem->dwFlags & 32768)
		return 0;
	return ITEMSPackItem(hItem, pbBuffer, nSize, TRUE, TRUE, FALSE);
}

int __stdcall ItemSavePackList(PTINVENTORY hInventory, BYTE *pbBuffer, int nSize, DWORD dwUnused)
{
	BYTE *pbStart;
	int nCount;
	DWORD dwNode;
	HUNIT hItem;
	HUNIT hFirst;
	HUNIT hLeft;
	HUNIT hRight;
	BYTE bLocation;

	pbStart = pbBuffer;
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	*(WORD *)pbBuffer = ITEMSAVE_TAG;
	pbBuffer += sizeof(WORD);
	nCount = ItemSaveCountItems(hInventory);
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	*(WORD *)pbBuffer = (WORD)nCount;
	pbBuffer += sizeof(WORD);
	if (hInventory == NULL)
		return pbBuffer - pbStart;

	dwNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory);
	while (dwNode)
	{
		hItem = (HUNIT)D2CommonINVENTORYNodeGetKeyA(dwNode);
		bLocation = D2CommonITEMSGetCategory(hItem);
		if (D2CommonINVENTORYNodeGetCategory(dwNode) == 3 && (bLocation == 4 || bLocation == 5))
		{
			dwNode = D2CommonINVENTORYNodeGetNext(dwNode);
			continue;
		}
		pbBuffer += ItemSavePackItem(hItem, pbBuffer, nSize - (pbBuffer - pbStart));
		dwNode = D2CommonINVENTORYNodeGetNext(dwNode);
	}

	hFirst = (HUNIT)D2CommonINVENTORYFindEquippedMatch(hInventory);
	hLeft = (HUNIT)D2CommonINVENTORYGetLocSlot(hInventory, 4);
	hRight = (HUNIT)D2CommonINVENTORYGetLocSlot(hInventory, 5);
	if (hFirst != NULL)
	{
		if (hLeft == hFirst)
		{
			pbBuffer += ItemSavePackItem(hLeft, pbBuffer, nSize - (pbBuffer - pbStart));
			if (hRight != NULL)
				pbBuffer += ItemSavePackItem(hRight, pbBuffer, nSize - (pbBuffer - pbStart));
		}
		else
		{
			pbBuffer += ItemSavePackItem(hRight, pbBuffer, nSize - (pbBuffer - pbStart));
			if (hLeft != NULL)
				pbBuffer += ItemSavePackItem(hLeft, pbBuffer, nSize - (pbBuffer - pbStart));
		}
	}
	else
	{
		if (hLeft != NULL)
			pbBuffer += ItemSavePackItem(hLeft, pbBuffer, nSize - (pbBuffer - pbStart));
		if (hRight != NULL)
			pbBuffer += ItemSavePackItem(hRight, pbBuffer, nSize - (pbBuffer - pbStart));
	}

	hItem = (HUNIT)D2CommonINVENTORYGetCursorItem(hInventory);
	if (hItem != NULL)
		pbBuffer += ItemSavePackItem(hItem, pbBuffer, nSize - (pbBuffer - pbStart));
	return pbBuffer - pbStart;
}

int __stdcall ItemSaveUnpack(PTITEMSAVE ptItemSave, BYTE *pbBuffer)
{
	BITBUFFER tBuffer;
	DWORD i;
	int nOldId;
	PTITEMSTXT ptStats;
	BYTE bChar;

	memset(ptItemSave, 0, sizeof(ITEMSAVE));
	FogBitManipInitBuffer(&tBuffer, pbBuffer, ITEMSAVE_BUFFER);
	ptItemSave->dwFlags = FogBitManipReadUnsigned(&tBuffer, 32);
	if (D2CommonITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_NEW))
	{
		if (D2CommonITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_COMPACT))
		{
			ptItemSave->wVersion = (BYTE)FogBitManipReadUnsigned(&tBuffer, 10);
			ptItemSave->bLocation = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->nLevelId = 1;
			ptItemSave->bMode = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->dwX = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->dwY = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->bPage = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
			if (D2CommonITEMSMaskFlags(ptItemSave->dwFlags, 65536))
			{
				ptItemSave->dwItemCode = ITEMSAVE_EAR_CODE;
				ptItemSave->nModClass = FogBitManipReadUnsigned(&tBuffer, 3);
				ptItemSave->bEarLevel = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
				for (i = 0; i < 16; i++)
					ptItemSave->szPlayerName[i] = (BYTE)FogBitManipReadUnsigned(&tBuffer, 7);
			}
			else
				ptItemSave->dwItemCode = FogBitManipReadUnsigned(&tBuffer, 32);
		}
		else
		{
			ptItemSave->wVersion = (BYTE)FogBitManipReadUnsigned(&tBuffer, 10);
			ptItemSave->dwItemCode = FogBitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->bLocation = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->bNumItemsAttached = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->nLevelId = (BYTE)FogBitManipReadUnsigned(&tBuffer, 12);
			ptItemSave->bMode = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->bSpecMods = (BYTE)FogBitManipReadUnsigned(&tBuffer, 4);
			ptItemSave->nValue = FogBitManipReadSigned(&tBuffer, 20);
			ptItemSave->dwDurability = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
			ptItemSave->dwMaxDurability = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
			ptItemSave->dwX = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->dwY = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->nModClass = FogBitManipReadSigned(&tBuffer, 10);
			ptItemSave->dwInitSeed = FogBitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->dwItemSeed = FogBitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->bPage = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
		}
		ptItemSave->nId = D2CommonItemTblsFindItemIndexByCode(ptItemSave->dwItemCode);
		return FogBitManipGetBytesUsed(&tBuffer);
	}
	ptItemSave->wVersion = 0;
	if (D2CommonITEMSMaskFlags(ptItemSave->dwFlags, 65536))
	{
		ptItemSave->bLocation = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
		ptItemSave->nLevelId = 1;
		FogBitManipReadSigned(&tBuffer, 10);
		ptItemSave->nId = D2CommonItemTblsFindItemIndexByCode(ITEMSAVE_EAR_CODE);
		ptItemSave->bMode = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
		ptItemSave->dwX = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
		ptItemSave->dwY = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
		ptItemSave->nModClass = FogBitManipReadSigned(&tBuffer, 10);
		ptItemSave->bPage = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
		ptItemSave->bEarLevel = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
		for (i = 0; i < 16; i++)
		{
			bChar = (BYTE)FogBitManipReadUnsigned(&tBuffer, 7);
			ptItemSave->szPlayerName[i] = bChar;
			if (!bChar)
				break;
		}
		ptItemSave->dwItemCode = ITEMSAVE_EAR_CODE;
		return ITEMSAVE_PACKED;
	}
	ptItemSave->bLocation = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
	ptItemSave->bNumItemsAttached = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->nLevelId = (BYTE)FogBitManipReadUnsigned(&tBuffer, 12);
	nOldId = FogBitManipReadSigned(&tBuffer, 10);
	ptItemSave->bMode = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->bSpecMods = (BYTE)FogBitManipReadUnsigned(&tBuffer, 4);
	ptItemSave->nValue = FogBitManipReadSigned(&tBuffer, 20);
	ptItemSave->dwDurability = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->dwMaxDurability = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->dwX = (BYTE)FogBitManipReadUnsigned(&tBuffer, 5);
	ptItemSave->dwY = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->nModClass = FogBitManipReadSigned(&tBuffer, 10);
	ptItemSave->dwInitSeed = FogBitManipReadUnsigned(&tBuffer, 32);
	ptItemSave->dwItemSeed = FogBitManipReadUnsigned(&tBuffer, 32);
	ptItemSave->bPage = (BYTE)FogBitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->nId = ItemTblsGetItemIndex(nOldId);
	ptStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(ptItemSave->nId);
#line 516
	D2ASSERT(ptStats);
	ptItemSave->dwItemCode = ptStats->code;
	return ITEMSAVE_PACKED;
}
