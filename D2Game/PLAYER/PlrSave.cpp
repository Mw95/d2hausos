#include <stdio.h>	/* The statement logic of PlrSavePackItem, PlrSaveToDatabase, PlrSaveReadItems, PlrSaveReadHeader, PlrSaveReadQuests, PlrSaveReadItemBuffers and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\PlrSave.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../SKILLS/Skills.h"
#include "Fog.h"
#include "UnitStat.h"
#include "../MONSTER/MonsterAI.h"
#include "../UNIT/SUNITNPC.h"
#include "PlrIntro.h"
#include "../D2HELL/CRC.h"
#include "../MONSTER/Monster.h"

#define DIABLO2_NUMACTS		4
#define SAVE_MAGIC			0xAA55AA55
#define SAVE_VERSION		89
#define SAVE_TAG_ITEMS		19786

#define ITEMSAVE_PACKED		25
#define ITEMSAVE_BUFFER		64
#define ITEMSAVE_FLAG_NEW	1048576
#define ITEMSAVE_FLAG_COMPACT	2097152
#define ITEMSAVE_EAR_CODE	544366949
#define SAVE_BUFFER_SIZE	8192

#pragma pack(push, 1)
struct SAVEQUESTS
{
 	DWORD		dwTag;
 	DWORD		dwField04;
 	WORD		wSize;
 	BYTE		abQuests[3][96];
};
struct SAVEWAYPOINTS
{
 	WORD		wTag;
 	DWORD		dwField02;
 	WORD		wSize;
 	WORD		awWaypoints[3][12];
};
struct SAVEINTRO
{
 	WORD		wTag;
 	WORD		wSize;
 	DWORD		adwBits0[3][2];
 	DWORD		adwBits1[3][2];
};
struct SAVECORPSE
{
 	DWORD		field_00;
 	int			nX;
 	int			nY;
};
struct SAVEPET
{
 	WORD		wTag;
 	DWORD		dwSeed;
 	WORD		wHireId;
};

struct THIREABLESAVEEX
{
 	WORD		wTag;
 	DWORD		dwFlags;
 	DWORD		dwSeed;
 	WORD		wName;
 	WORD		wHireId;
 	DWORD		dwExperience;
};

struct SAVEHOTKEY
{
 	BYTE		bSkill;
 	BYTE		bHand;
 	DWORD		dwUnused;
};
struct SAVEHOTKEYS
{
 	SAVEHOTKEY	atKeys[8];
 	DWORD		dwSwapLeft;
 	DWORD		dwSwapRight;
};
#pragma pack(pop)

void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct);
static UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave);


struct ITEMBRIEF
{
 	DWORD		dwClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	BYTE		unobserved_09[20 - 9];
 	int			nSockets;
};
typedef struct ITEMBRIEF ITEMBRIEF;

DWORD gdwPlrSaveEnabled = 1;

void __fastcall PlrSaveSetEnabled(DWORD dwEnabled)
{
	gdwPlrSaveEnabled = dwEnabled;
}

int __fastcall PlrMsgLoadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;

	if (pnAttached)
		*pnAttached = 0;
	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
	if (hItem == NULL)
		return 12;
	switch (UnitGetMode(hItem))
	{
	case ITEMMODE_STORED:
	{
		DWORD dwX, dwY;
		BYTE bWidth, bHeight;

		UnitSetMode(hItem, ITEMMODE_CURSOR);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
#line 177
		ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
		UnitSetX(hItem, dwX);
		UnitSetY(hItem, dwY);
#line 186
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), FALSE, TRUE, NULL))
			return 12;
		break;
	}
	case ITEMMODE_EQUIPPED:
	{
		int nResult;

		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!ITEMSModeEquipCursorItem(ptGame, hUnit, UnitGetId(hItem), ptItemSave->bLocation, TRUE, &nResult))
			return 12;
		break;
	}
	case ITEMMODE_BELT:
	{
		int nResult;

		UnitSetMode(hItem, ITEMMODE_CURSOR);
		UnitSetX(hItem, ptItemSave->dwX);
		UnitSetY(hItem, ptItemSave->dwY);
		if (!ITEMSModePutInBelt(ptGame, hUnit, UnitGetId(hItem), ptItemSave->dwX, FALSE, &nResult))
			return 12;
		break;
	}
	case ITEMMODE_CURSOR:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		INVENTORYSetCursorItem(hUnit->ptInventory, hItem);
		if (!ITEMSModeSetHandItem(ptGame, hUnit, hItem))
			return 12;
		break;
	case ITEMMODE_SOCKETED:
	{
		int nResult;

		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!*phParent)
			return 12;
		if (!ITEMSModeSocketGem(ptGame, hUnit, UnitGetId(hItem), UnitGetId(*phParent), &nResult, FALSE, TRUE, FALSE))
			return 12;
		break;
	}
	default:
		return 12;
	}
	if (ptItemSave->bNumItemsAttached > 0)
		*phParent = hItem;
	if (pnAttached)
		*pnAttached = ptItemSave->bNumItemsAttached;
	return 0;
}

static UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave)
{
	ITEMCREATE tCreate;
	UNIT *hItem;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.wVersion = ptItemSave->wVersion;
	tCreate.nLevel = ptItemSave->nLevelId;
	tCreate.dwClassId = ptItemSave->nId;
	tCreate.dwMode = ptItemSave->bMode;
	tCreate.wCreateFlags = 1;
	tCreate.ptGame = ptGame;
	tCreate.nX = ptItemSave->dwX;
	tCreate.nY = ptItemSave->dwY;
	tCreate.dwQuality = ptItemSave->bSpecMods;
	tCreate.nQuantity = ptItemSave->nValue;
	tCreate.nDurability = ptItemSave->dwDurability;
	tCreate.nMaxDurability = ptItemSave->dwMaxDurability;
	tCreate.dwSeed = ptItemSave->dwInitSeed;
	tCreate.hRoom = NULL;
	tCreate.dwItemSeed = ptItemSave->dwItemSeed;
	tCreate.dwFlags = ptItemSave->dwFlags;
	tCreate.dwFileIndex = ptItemSave->nModClass;
	tCreate.dwRecreate = 1;
	strcpy(tCreate.szName, ptItemSave->szPlayerName);
	tCreate.bEarLevel = ptItemSave->bEarLevel;
	hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	if (hItem == NULL)
		return hItem;
	ITEMSDataSetUniqueOrSetRow(hItem, ptItemSave->nModClass);
	ITEMSDataSetPage(hItem, ptItemSave->bPage);
	return hItem;
}


int __fastcall PlrSaveLoadItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent)
{
	int nResult;

	switch (UnitGetMode(hItem))
	{
	case ITEMMODE_STORED:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
#line 271
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), FALSE, TRUE, NULL))
			return 12;
		break;
	case ITEMMODE_EQUIPPED:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!ITEMSModeEquipCursorItem(ptGame, hUnit, UnitGetId(hItem), ITEMSGetCategory(hItem), TRUE, &nResult))
			return 12;
		break;
	case ITEMMODE_BELT:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!ITEMSModePutInBelt(ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), FALSE, &nResult))
			return 12;
		break;
	case ITEMMODE_CURSOR:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		INVENTORYSetCursorItem(hUnit->ptInventory, hItem);
		if (!ITEMSModeSetHandItem(ptGame, hUnit, hItem))
			return 12;
		break;
	case ITEMMODE_SOCKETED:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (hParent == NULL)
			return 12;
		if (!ITEMSModeSocketGem(ptGame, hUnit, UnitGetId(hItem), UnitGetId(hParent), &nResult, FALSE, FALSE, FALSE))
			return 12;
		break;
	default:
		return 12;
	}
	return 0;
}

void __stdcall PlrSaveCharacterStd(GAME *ptGame, UNIT *hUnit, const char *pszName)
{
	PlrSaveCharacter(ptGame, hUnit, pszName, FALSE);
}





extern int __fastcall PlrSavePackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving);
__inline int __fastcall PlrSavePackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	int nLength;

	if (hItem == NULL || UnitReadFlag(hItem, 32768))
		return 0;
	if (!fTrade && fLeaving && !INVENTORYModeCanSaveItem(hItem))
		return 0;
	nLength = ITEMSPackItem(hItem, pbBuffer, nSize, TRUE, TRUE, FALSE);
	if (!nLength)
	{
#line 1811
		D2ASSERT(!"Character has too many items");
	}
	return nLength;
}

#define UnitGetStats(hUnit)	((hUnit)->hStats)

#line 320
static __inline int PlrSaveCountItems(void *hInventory)
{
	int nCount;
	void *ptNode;
	UNIT *hItem;

	nCount = 0;
	if (hInventory == NULL)
		return 0;

	if (INVENTORYGetCursorItem(hInventory))
		nCount = 1;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode != NULL; )
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (hItem != NULL)
			nCount++;
	}
	return nCount;
}

int __fastcall PlrSavePackItems(GAME *ptGame, UNIT *hUnit, void *hInventory, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	BYTE *pbStart;
	WORD *pwCount;
	WORD wCount;
	void *ptNode;
	UNIT *hItem;
	UNIT *hFirst;
	UNIT *hLeft;
	UNIT *hRight;
	BYTE bLocation;
	int nLength;
	int nLeft;

	pbStart = pbBuffer;
	if (nSize < (int)sizeof(WORD))
		return 0;
	*(WORD *)pbBuffer = SAVE_TAG_ITEMS;
	pbBuffer += sizeof(WORD);
	wCount = (WORD)PlrSaveCountItems(hInventory);
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	pwCount = (WORD *)pbBuffer;
	*pwCount = wCount;
	pbBuffer += sizeof(WORD);
	if (hInventory == NULL)
		return pbBuffer - pbStart;
	ptNode = INVENTORYGetCategoryListHead(hInventory);
	while (ptNode != NULL)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		bLocation = ITEMSGetCategory(hItem);
		if (INVENTORYNodeGetCategory(ptNode) == 3 && (bLocation == 4 || bLocation == 5))
		{
			ptNode = INVENTORYNodeGetNext(ptNode);
			continue;
		}
		nLeft = nSize - (pbBuffer - pbStart);
		nLength = PlrSavePackItem(ptGame, hUnit, hItem, pbBuffer, nLeft, fTrade, fLeaving);
		if (nLength < 0)
			return -1;
		pbBuffer += nLength;
		if (!nLength && wCount > 0)
			wCount--;
		ptNode = INVENTORYNodeGetNext(ptNode);
	}
	hFirst = INVENTORYFindEquippedMatch(hInventory);
	hLeft = INVENTORYGetLocSlot(hInventory, BODYLOC_RARM);
	hRight = INVENTORYGetLocSlot(hInventory, BODYLOC_LARM);
	if (hFirst != NULL)
	{
		if (hLeft == hFirst)
		{
			nLeft = nSize - (pbBuffer - pbStart);
			nLength = PlrSavePackItem(ptGame, hUnit, hLeft, pbBuffer, nLeft, fTrade, fLeaving);
			if (nLength < 0)
				return -1;
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
			if (hRight != NULL)
			{
				nLeft = nSize - (pbBuffer - pbStart);
				nLength = PlrSavePackItem(ptGame, hUnit, hRight, pbBuffer, nLeft, fTrade, fLeaving);
				if (nLength < 0)
					return -1;
				pbBuffer += nLength;
				if (!nLength && wCount > 0)
					wCount--;
			}
		}
		else
		{
			nLeft = nSize - (pbBuffer - pbStart);
			nLength = PlrSavePackItem(ptGame, hUnit, hRight, pbBuffer, nLeft, fTrade, fLeaving);
			if (nLength < 0)
				return -1;
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
			if (hLeft != NULL)
			{
				nLeft = nSize - (pbBuffer - pbStart);
				nLength = PlrSavePackItem(ptGame, hUnit, hLeft, pbBuffer, nLeft, fTrade, fLeaving);
				if (nLength < 0)
					return -1;
				pbBuffer += nLength;
				if (!nLength && wCount > 0)
					wCount--;
			}
		}
	}
	else
	{
		if (hLeft != NULL)
		{
			nLeft = nSize - (pbBuffer - pbStart);
			nLength = PlrSavePackItem(ptGame, hUnit, hLeft, pbBuffer, nLeft, fTrade, fLeaving);
			if (nLength < 0)
				return -1;
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
		}
		if (hRight != NULL)
		{
			nLeft = nSize - (pbBuffer - pbStart);
			nLength = PlrSavePackItem(ptGame, hUnit, hRight, pbBuffer, nLeft, fTrade, fLeaving);
			if (nLength < 0)
				return -1;
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
		}
	}
	hItem = INVENTORYGetCursorItem(hInventory);
	if (UnitGetType(hItem) == UNIT_ITEM)
	{
		nLeft = nSize - (pbBuffer - pbStart);
		nLength = PlrSavePackItem(ptGame, hUnit, hItem, pbBuffer, nLeft, fTrade, fLeaving);
		if (nLength < 0)
			return -1;
		pbBuffer += nLength;
		if (!nLength && wCount > 0)
			wCount--;
	}
	*pwCount = wCount;
	return pbBuffer - pbStart;
}

int __fastcall PlrSaveWriteItems(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	int nLength;
	void *pInventory;

	if (fTrade && UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nLength = PlrTradeCopyItems(hUnit, pbBuffer, nSize);
		if (nLength)
			return nLength;
	}
	pInventory = hUnit->ptInventory;
	return PlrSavePackItems(ptGame, hUnit, pInventory, pbBuffer, nSize, fTrade, fLeaving);
}

/* STAND-IN: dead function: the corpse section of the old save format (live until 1.08), no caller in 1.10, dropped by the link; 1.10's .data still has its "nLength > 0" in front of PlrSaveToDatabase's texts */
int __fastcall PlrSaveWriteCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fLeaving)
{
	void *pInventory;
	SAVECORPSE tCorpse;
	int nX;
	int nY;
	UNIT *hCorpse;
	void *ptNode;
	WORD wCount;
	int nLength;

	hCorpse = NULL;
	wCount = 0;
	pInventory = hUnit->ptInventory;
	ptNode = INVENTORYGetTrackedListHead(pInventory);
	if (ptNode != NULL)
	{
		hCorpse = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)(INVENTORYNodeGetTrackedKey(ptNode)));
		if (hCorpse != NULL)
			wCount = 1;
	}
	*(WORD *)pbBuffer = SAVE_TAG_ITEMS;
	pbBuffer += 2;
	nSize -= 4;
	*(WORD *)pbBuffer = wCount;
	pbBuffer += 2;
	if (hCorpse == NULL)
		return 4;
	nX = UnitReadX(hCorpse);
	nY = UnitReadY(hCorpse);
	if (nSize < sizeof(tCorpse))
		D2FATAL("Out of memory in save buffer.\n");
	tCorpse.nX = nX;
	tCorpse.nY = nY;
	*(SAVECORPSE *)pbBuffer = tCorpse;
	pbBuffer += sizeof(tCorpse);
	nSize -= sizeof(tCorpse);
	nLength = PlrSavePackItems(ptGame, hCorpse, hCorpse->ptInventory, pbBuffer, nSize, FALSE, fLeaving);
	D2ASSERT(nLength > 0);
	return nLength + 4 + sizeof(tCorpse);
}





static int sgnPlrSaveUnchanged = 0;



static __inline int PlrSaveWriteBuffer(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, BOOL fTrade, BOOL fLeaving);
static __inline int PlrSaveWriteBuffer(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, BOOL fTrade, BOOL fLeaving)
{
	int nLength;

	nLength = 0;
	PlrSave2WriteCharacter(ptGame, hUnit, pbBuffer, &nLength, SAVE_BUFFER_SIZE, fTrade, fLeaving);
	return nLength;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00531d60, 00531de0) */
void __fastcall PlrSaveByteToHex(char *pszHex, BYTE bValue)
{
	char acDigits[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' };

	pszHex[0] = acDigits[bValue >> 4];
	pszHex[1] = acDigits[bValue & 15];
}

char *__fastcall PlrSaveBytesToHex(char *pszHex, const BYTE *pbData, int nLength)
{
	if (nLength <= 0)
		return NULL;
	*pszHex++ = '0';
	*pszHex++ = 'x';
	do
	{
		PlrSaveByteToHex(pszHex, *pbData);
		pszHex += 2;
		pbData++;
		nLength--;
	}
	while (nLength);
	*pszHex = 0;
	return pszHex;
}


DWORD __fastcall PlrSaveComputeChecksum(SAVE2HEADER *ptHeader, DWORD dwSize)
{
	DWORD dwVersion;
	DWORD dwHeaderSum;
	DWORD dwSaveTime;
	DWORD dwField34;
	DWORD dwSeed;
	DWORD dwResult;

	dwVersion = ptHeader->dwVersion;
	dwHeaderSum = 0;
	dwSaveTime = 0;
	dwField34 = 0;
	dwSeed = 0;
	if (dwVersion > 91)
	{
		dwHeaderSum = ptHeader->dwChecksum;
		dwSaveTime = ptHeader->dwSaveTime;
		dwField34 = ptHeader->dwField34;
		dwSeed = ptHeader->dwSeed;
		ptHeader->dwChecksum = 0;
		ptHeader->dwSaveTime = 0;
		ptHeader->dwField34 = 0;
		ptHeader->dwSeed = 0;
	}
	dwResult = CRCCompute((BYTE *)ptHeader, dwSize);
	if (dwVersion > 91)
	{
		ptHeader->dwChecksum = dwHeaderSum;
		ptHeader->dwSaveTime = dwSaveTime;
		ptHeader->dwField34 = dwField34;
		ptHeader->dwSeed = dwSeed;
	}
	return dwResult;
}


BOOL __fastcall PlrSaveToDatabase(GAME *ptGame, UNIT *hUnit, const char *pszName, const char *pszAccount, BOOL fTrade, DWORD dwTokenResult, BOOL fLeaving, DWORD dwDatabase)
{
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	int nLength;
	CLIENT *ptClient;
	DWORD dwOldChecksum;
	DWORD dwChecksum;
	BOOL fSame;
	BYTE *pbData;
	SAVE2HEADER *ptOld;
	SAVE2HEADER *ptNew;
	DWORD dwVersionBefore;
	DWORD dwOldHeaderSum;
	DWORD dwOldSaveTime;
	DWORD dwOldField34;
	DWORD dwOldSeed;
	DWORD dwVersionNow;
	DWORD dwNewHeaderSum;
	DWORD dwNewSaveTime;
	DWORD dwNewField34;
	DWORD dwNewSeed;
	int nUsed;
	int i;

	if (!gdwPlrSaveEnabled)
		return FALSE;
	nLength = PlrSaveWriteBuffer(ptGame, hUnit, abBuffer + 2, fTrade, fLeaving);
	if (nLength <= 0)
	{
#line 2512
		D2FATAL("Unable to save player to stream.\n");
	}
	nLength += 2;
	*(WORD *)abBuffer = (WORD)nLength;
#line 2537
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwOldChecksum = ClientGetChecksum(ptClient);
	dwChecksum = PlrSaveComputeChecksum((SAVE2HEADER *)(abBuffer + 2), nLength - 2);
	fSame = dwChecksum == dwOldChecksum;
	if (fSame)
	{
		pbData = ClientGetBuffer(ptClient);
		nUsed = ClientGetBufferUsed(ptClient);
#line 2548
		D2ASSERT(pbData != NULL);
		fSame = TRUE;
		if (nUsed != nLength - 2)
			fSame = FALSE;
		else
		{

			ptOld = (SAVE2HEADER *)pbData;
			ptNew = (SAVE2HEADER *)(abBuffer + 2);
			dwVersionBefore = ptOld->dwVersion;
			dwOldHeaderSum = 0;
			dwOldSaveTime = 0;
			dwOldField34 = 0;
			dwOldSeed = 0;
			if (dwVersionBefore > 91)
			{
				dwOldHeaderSum = ptOld->dwChecksum;
				dwOldSaveTime = ptOld->dwSaveTime;
				dwOldField34 = ptOld->dwField34;
				dwOldSeed = ptOld->dwSeed;
				ptOld->dwChecksum = 0;
				ptOld->dwSaveTime = 0;
				ptOld->dwField34 = 0;
				ptOld->dwSeed = 0;
			}
			dwVersionNow = ptNew->dwVersion;
			dwNewHeaderSum = 0;
			dwNewSaveTime = 0;
			dwNewField34 = 0;
			dwNewSeed = 0;
			if (dwVersionNow > 91)
			{
				dwNewHeaderSum = ptNew->dwChecksum;
				dwNewSaveTime = ptNew->dwSaveTime;
				dwNewField34 = ptNew->dwField34;
				dwNewSeed = ptNew->dwSeed;
				ptNew->dwChecksum = 0;
				ptNew->dwSaveTime = 0;
				ptNew->dwField34 = 0;
				ptNew->dwSeed = 0;
			}
			for (i = 0; i < nUsed; i++)
			{
				if (pbData[i] != abBuffer[i + 2])
				{
					fSame = FALSE;
					break;
				}
			}
			if (dwVersionBefore > 91)
			{
				ptOld->dwChecksum = dwOldHeaderSum;
				ptOld->dwSaveTime = dwOldSaveTime;
				ptOld->dwField34 = dwOldField34;
				ptOld->dwSeed = dwOldSeed;
			}
			if (dwVersionNow > 91)
			{
				ptNew->dwChecksum = dwNewHeaderSum;
				ptNew->dwSaveTime = dwNewSaveTime;
				ptNew->dwField34 = dwNewField34;
				ptNew->dwSeed = dwNewSeed;
			}
		}
		if (!fSame)
			GameLog(7, "[SAVE] *** %s len:%d checksums matched but data didn't ***", pszName, nLength - 2);
	}
	if (fSame)
	{
			sgnPlrSaveUnchanged++;
			if (ptEventCallbackTable != NULL && ptEventCallbackTable->fpRelockDatabaseCharacter)
				((void (__fastcall *)(DWORD *, const char *, const char *))ptEventCallbackTable->fpRelockDatabaseCharacter)(&dwDatabase, pszName, pszAccount);
			ClientSetDatabase(ptClient, dwDatabase);
			return FALSE;
	}
	ClientSetDatabase(ptClient, dwDatabase);
	ClientSetChecksum(ptClient, dwChecksum);
	if (ptEventCallbackTable != NULL)
	{
		if (ptEventCallbackTable->fpSaveDatabaseCharacter)
		{
#line 2690
			D2ASSERTCODE(ptEventCallbackTable->fpSaveDatabaseCharacter);
			((PFNSAVEDATABASECHARACTER)ptEventCallbackTable->fpSaveDatabaseCharacter)(&dwDatabase, pszName, pszAccount, abBuffer, nLength, dwTokenResult);
			ClientSetBuffer(ptClient, abBuffer + 2, nLength - 2);
		}
	}
	return TRUE;
}

static __inline void __fastcall PlrSaveToFile(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, BOOL fTrade, BOOL fLeaving)
{
	char szFile[500];
	char szPath[1024];
	FILE *pFile;
	int nLength;

	if (!gdwPlrSaveEnabled)
		return;
	SafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2s", szPath, pszName);
	nLength = PlrSaveWriteBuffer(ptGame, hUnit, pbBuffer, fTrade, fLeaving);
	if (nLength <= 0)
		return;
	pFile = fopen(szFile, "wb");
	if (pFile != NULL)
	{
		fwrite(pbBuffer, nLength, 1, pFile);
		fclose(pFile);
		return;
	}
	ErrorManagerLog("Unable to open player save file %s", szFile);
}



static __inline void __fastcall PlrSaveToClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BYTE *pbBuffer, BOOL fTrade)
{
	int nLength;

	if (ClientGetBuffer(ptClient))
		ClientFreeBuffer(ptClient);
	nLength = PlrSaveWriteBuffer(ptGame, hUnit, pbBuffer, fTrade, FALSE);
#line 2774
	D2ASSERT(nLength > 0);
	DWORD dwClientId = ClientGetId(ptClient);
	ClientsAppendData(dwClientId, pbBuffer, nLength, nLength, FALSE, 0, 0);
	ClientSetDataSending(ptClient);
}

BOOL __fastcall PlrSaveCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName, BOOL fLeaving)
{
	char szAccount[51];
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	CLIENT *ptClient;
	DWORD dwType, dwId, dwTokenResult;
	DWORD dwDatabase;
	BOOL fTrade;
	BOOL bResult;

	if (hUnit == NULL)
		return FALSE;
	hUnit->dwFlags &= ~2;
	if (StatsGetState(hUnit, STATE_PLAYERBODY))
		ErrorManagerLog("[SAVE ERROR] Tried to save a dead body!\n");
	fTrade = FALSE;
	dwType = 6;
	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
		fTrade = TRUE;
#line 2825
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	ClientGetAccount(ptClient, szAccount);
	ClientGetTokenResult(ptClient, &dwTokenResult);
	ClientGetDatabase(ptClient, &dwDatabase);
	bResult = TRUE;
	if (ptGame->bGameType != 1 && ptGame->bGameType != 2)
	{
		if (ptEventCallbackTable != NULL)
			bResult = PlrSaveToDatabase(ptGame, hUnit, pszName, szAccount, fTrade, dwTokenResult, fLeaving, dwDatabase);
		else
			PlrSaveToFile(ptGame, hUnit, pszName, abBuffer, fTrade, fLeaving);
	}
	else
		PlrSaveToClient(ptGame, hUnit, ptClient, abBuffer, fTrade);
	return bResult;
}

static __inline void PlrSaveAttachUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	PLRINFO *ptPlrInfo;

	ClientSetPlayerUnit(ptClient, hUnit);
	SUnitSetClient(hUnit, ptClient);
	UnitSetPlayerName(hUnit, ClientGetName(ptClient));
	SUnitInitSeed(hUnit, &ptGame->tSeed);
	UnitSetMode(hUnit, 1);
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	ptPlrInfo->hTrade = NULL;
	ptPlrInfo->dwTradeState = 0;
	ptPlrInfo->dwTradeEndTick = 0;
	ptPlrInfo->dwTradeMsgTick = 0;
}






static __inline BOOL PlrSaveIsExpansion(WORD wExpansion)
{
	return wExpansion != 0;
}

int __fastcall PlrSaveReadHeader(GAME *ptGame, CLIENT *ptClient, const BYTE *pbData, UNIT **phUnit, BOOL *pfNew, DWORD *pdwVersion, DWORD *pdwField1e, DWORD *pdwField1c, DWORD *pdwLeftSkillId, DWORD *pdwRightSkillId, int *pnRead)
{
	SAVEHEADER tSaveHeader;
	char szGuildName[28];
	char szGuildTag[4];
	UNIT *hUnit;
	DWORD dwLevel;
	BYTE bAct, bDifficulty;
	int i, nClass;
	char *pszName;
	DWORD dwFlags;
	DWORD dwExpansion;
	int nSkill;
	BYTE *pbKey;

	*pnRead = 0;
	memcpy(&tSaveHeader, pbData, sizeof(tSaveHeader));
	ClientSetFlags(ptClient, 0);
	if (tSaveHeader.dwMagic != SAVE_MAGIC)
	{
		if (ptEventCallbackTable == NULL)
			goto lbOne;
		*pfNew = TRUE;
		return 0;
	}
	if (tSaveHeader.wSize != sizeof(tSaveHeader))
	{
		if (ptEventCallbackTable != NULL)
		{
			*pfNew = TRUE;
			return 0;
		}
		return 14;
	}
	*pdwVersion = tSaveHeader.dwVersion;
	if (tSaveHeader.dwVersion < 71 || tSaveHeader.dwVersion > 96)
	{
		if (ptEventCallbackTable != NULL)
		{
			*pfNew = TRUE;
			return 9;
		}
		goto lbOne;
	}
	tSaveHeader.szName[15] = 0;
	pszName = ClientGetName(ptClient);
	pszName[15] = 0;
	if (_stricmp(pszName, tSaveHeader.szName))
	{
		*pfNew = FALSE;
		goto lbOne;
	}
	dwExpansion = tSaveHeader.dwFlags & 32;
	dwFlags = tSaveHeader.dwFlags;
	if (PlrSaveIsExpansion(dwExpansion))
	{
		if (!ptGame->fExpansion)
		{
			ErrorManagerLog("[PLAYER LOAD]  Error Loading:%s  Error:SYSERROR_NOTEXPANSIONGAME\n", ClientGetName(ptClient));
			return 24;
		}
	}
	else if (ptGame->fExpansion)
	{
		ErrorManagerLog("[PLAYER LOAD]  Error Loading:%s  Error:SYSERROR_EXPANSIONGAME\n", ClientGetName(ptClient));
		return 23;
	}
	if (tSaveHeader.dwFlags & 64)
	{
		if (!ptGame->fLadder)
		{
			ErrorManagerLog("[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_NOTLADDERGAME\n", ClientGetName(ptClient));
			ClientSetPlayerUnit(ptClient, NULL);
			return 26;
		}
	}
	else if (ptGame->fLadder)
	{
		ErrorManagerLog("[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_LADDERGAME\n", ClientGetName(ptClient));
		ClientSetPlayerUnit(ptClient, NULL);
		return 25;
	}
	if (tSaveHeader.dwFlags & 4)
	{
		if (tSaveHeader.dwFlags & 8)
			return 21;
		if (!(ArenaGetFlags(ptGame) & 2048))
			return 20;
	}
	else if (ArenaGetFlags(ptGame) & 2048)
		return 19;
	dwLevel = (dwFlags >> 8) & 31;
	if ((int)dwLevel < 8 && ptGame->bDifficultyLevel > 1)
		return 18;
	if (PlrSaveIsExpansion(dwExpansion) && (int)dwLevel < 5 && ptGame->bDifficultyLevel > 0)
		return 17;
	if ((int)dwLevel < 4 && ptGame->bDifficultyLevel > 0)
		return 17;
	ClientSetGuildField(ptClient, tSaveHeader.wGuildFlags);
	memcpy(szGuildTag, &tSaveHeader.dwGuildTag, sizeof(szGuildTag));
	memcpy(szGuildName, tSaveHeader.szGuildName, sizeof(szGuildName));
	szGuildTag[3] = 0;
	szGuildName[sizeof(szGuildName) - 1] = 0;
	ClientSetGuildTag(ptClient, (const DWORD *)szGuildTag);
	ClientSetGuildName(ptClient, szGuildName);
	ClientSetGuildEmblem(ptClient, tSaveHeader.abGuildEmblem[0], tSaveHeader.abGuildEmblem[1], tSaveHeader.abGuildEmblem[2]);
	if (tSaveHeader.dwFlags & 1)
	{
		*pfNew = TRUE;
		tSaveHeader.dwFlags &= ~1;
		ClientSetFlags(ptClient, tSaveHeader.dwFlags);
		return 0;
	}
	ClientsSetWeaponSwitch(ptClient, (tSaveHeader.dwFlags >> 13) & 1);
	*pfNew = FALSE;
	nClass = tSaveHeader.wClass;
	ClientSetClass(ptClient, nClass);
	ClientSetFlags(ptClient, dwFlags);
	bAct = tSaveHeader.bAct & 15;
	bDifficulty = tSaveHeader.bAct >> 4;
	if (bAct >= NUM_ACTS || bDifficulty >= 3)
		goto lbNine;
	if (ptGame->bGameType == 3 && !ptGame->dwSeedFixed && ptGame->bDifficultyLevel == bDifficulty)
		ptGame->dwSeed = tSaveHeader.dwSeed;
	if (ptGame->bDifficultyLevel == bDifficulty)
		ClientSetAct(ptClient, bAct);
	else
		ClientSetAct(ptClient, 0);
	hUnit = SUnitCreate(UNIT_PLAYER, nClass, 0, 0, ptGame, NULL, 0, 0, 0);
	*phUnit = hUnit;
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ClientGetGame(ptClient), *phUnit, ptClient);
	*pdwField1e = 16;
	*pdwField1c = sgptDataTables->nNumSkills;
	if (tSaveHeader.wField1e > 16 || tSaveHeader.wField1c > sgptDataTables->nNumSkills)
	{
		if (ptEventCallbackTable != NULL)
		{
			*pfNew = TRUE;
			return 0;
		}
		goto lbOne;
	}
	if (tSaveHeader.wField1e != 16)
		*pdwField1e = tSaveHeader.wField1e;
	if (tSaveHeader.wField1c != sgptDataTables->nNumSkills)
		*pdwField1c = tSaveHeader.wField1c;
	for (i = 0, pbKey = &tSaveHeader.abHotkeys[0][1]; i < 8; i++, pbKey += 2)
	{
		nSkill = pbKey[-1];
		if (nSkill >= 156 && nSkill <= 216)
			nSkill += 65;
		else if (nSkill == 255)
			nSkill = -1;
		ClientSetPair(ptClient, i, nSkill, *pbKey, -1);
	}
	nSkill = tSaveHeader.bLeftSkillId;
	if (nSkill >= 156 && nSkill <= 216)
		nSkill += 65;
	else if (nSkill == 255)
		nSkill = -1;
	*pdwLeftSkillId = nSkill;
	nSkill = tSaveHeader.bRightSkillId;
	if (nSkill >= 156 && nSkill <= 216)
		nSkill += 65;
	else if (nSkill == 255)
		nSkill = -1;
	*pdwRightSkillId = nSkill;
	*pnRead = tSaveHeader.wSize;
	return 0;
lbOne:
	return 1;
lbNine:
	return 9;
}

extern int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int *pnRead);
__inline int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int *pnRead)
{
	SAVEQUESTS tQuests;
	SAVEQUESTS *ptQuests;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	memcpy(&tQuests, pbData, sizeof(tQuests));
	ptQuests = &tQuests;
	if (ptQuests->dwTag != 560951127)
		return 2;
	if (ptQuests->dwField04 != 6)
		return 2;
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	for (i = 0; i < 3; i++)
		QuestRecordCopyAndSweep(ptPlrInfo->apQuestRecords[i], ptQuests->abQuests[i], 96, 1);
	*pnRead = sizeof(tQuests);
	return 0;
}




int __fastcall PlrSaveReadWaypoints(UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int *pnRead)
{
	SAVEWAYPOINTS tWaypoints;
	SAVEWAYPOINTS *ptWaypoints;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	ptWaypoints = &tWaypoints;
	memcpy(ptWaypoints, pbData, sizeof(tWaypoints));
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	if (ptWaypoints->wTag != 21335)
		return 3;
	for (i = 0; i < 3; i++)
	{
		if (ptWaypoints->awWaypoints[i][0] == 258 || ptWaypoints->awWaypoints[i][0] == 257 || ptWaypoints->awWaypoints[i][0] == 0)
			WaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], ptWaypoints->awWaypoints[i]);
		else
			return 3;
	}
	*pnRead = sizeof(tWaypoints);
	return 0;
}

__inline int PlrSaveReadIntro(UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int *pnRead)
{
	SAVEINTRO tIntro;
	int i;

	*pnRead = 0;
	memcpy(&tIntro, pbData, sizeof(tIntro));
	if (tIntro.wTag != 30465)
		return 11;
	for (i = 0; i < 3; i++)
	{
		PlrIntroSetMetBits((UnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits0[i]);
		PlrIntroSetIntroducedBits((UnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits1[i]);
	}
	*pnRead = sizeof(tIntro);
	return 0;
}

int __fastcall PlrSaveReadStats(GAME *ptGame, UNIT *hUnit, const BYTE *pbData, int nStats, DWORD dwVersion, int *pnRead)
{
	int nCount, nValue, i;
	const BYTE *pbValues;

	*pnRead = 0;
	if (*(const WORD *)pbData != 26215)
		return 4;
	pbData += 2;
	pbValues = pbData + 3;
	nCount = 0;
	for (i = 0; i < nStats; i++)
	{
		if (pbData[i / 8] & (1 << (i & 7)))
		{
			nValue = *(const int *)&pbValues[4 * nCount];
			nCount++;
			StatsUnitSetValue(hUnit, i, nValue, 0);
		}
		else
			StatsUnitSetValue(hUnit, i, 0, 0);
	}
	nCount = nCount * 4 + 5;
	if (ArenaTestNoActChange(ptGame))
	{
		nValue = StatsUnitCalcMaxHp(hUnit);
		StatsUnitSetValue(hUnit, STATS_HITPOINTS, nValue, 0);
		nValue = StatsUnitCalcMaxMana(hUnit);
		StatsUnitSetValue(hUnit, STATS_MANA, nValue, 0);
	}
	nValue = StatsUnitCalcMaxStamina(hUnit);
	StatsUnitSetValue(hUnit, STATS_STAMINA, nValue, 0);
	*pnRead = nCount;
	return 0;
}

__inline void __fastcall PlrSaveAddSkill(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, int nSkill, BYTE bLevel)
{
	if (!bLevel)
		return;
	SkillsSetLevel(hUnit, nSkill, bLevel, 1);
}

int __fastcall PlrSaveReadSkills(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, const BYTE *pbData, DWORD dwUnused, DWORD dwVersion, int *pnRead)
{
	int nClass, nSkill, nRead, i;
	BYTE bLevel;

	*pnRead = 0;
	if (*(const WORD *)pbData != 26217)
		return 5;
	nClass = ClientGetClass(ptClient);
	for (i = 0; i < SkillsGetCountByClass(nClass); i++)
	{
		nSkill = SkillsGetFirstByClass(nClass, i);
		bLevel = pbData[i + 2];
		if (bLevel)
			SkillsSetLevel(hUnit, nSkill, bLevel, 1);
	}
	SCmdSendSkillList(ptClient, hUnit);
	nRead = SkillsGetCountByClass(nClass) + 2;
	SkillsRefreshUnit(hUnit);
	*pnRead = nRead;
	return 0;
}



int __fastcall PlrSaveUnpackItem(ITEMSAVE *ptItemSave, BYTE *pbBuffer)
{
	BITBUFFER tBuffer;
	DWORD i;
	int nOldId;
	ITEMSTXT *ptStats;
	BYTE bChar;

	memset(ptItemSave, 0, sizeof(ITEMSAVE));
	BitManipInitBuffer(&tBuffer, pbBuffer, ITEMSAVE_BUFFER);
	ptItemSave->dwFlags = BitManipReadUnsigned(&tBuffer, 32);
	if (ITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_NEW))
	{
		if (ITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_COMPACT))
		{
			ptItemSave->wVersion = (BYTE)BitManipReadUnsigned(&tBuffer, 10);
			ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->nLevelId = 1;
			ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
			if (ITEMSMaskFlags(ptItemSave->dwFlags, 65536))
			{
				ptItemSave->dwItemCode = ITEMSAVE_EAR_CODE;
				ptItemSave->nModClass = BitManipReadUnsigned(&tBuffer, 3);
				ptItemSave->bEarLevel = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
				for (i = 0; i < 16; i++)
					ptItemSave->szPlayerName[i] = (BYTE)BitManipReadUnsigned(&tBuffer, 7);
			}
			else
				ptItemSave->dwItemCode = BitManipReadUnsigned(&tBuffer, 32);
		}
		else
		{
			ptItemSave->wVersion = (BYTE)BitManipReadUnsigned(&tBuffer, 10);
			ptItemSave->dwItemCode = BitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->bNumItemsAttached = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->nLevelId = (BYTE)BitManipReadUnsigned(&tBuffer, 12);
			ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->bSpecMods = (BYTE)BitManipReadUnsigned(&tBuffer, 4);
			ptItemSave->nValue = BitManipReadSigned(&tBuffer, 20);
			ptItemSave->dwDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
			ptItemSave->dwMaxDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
			ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->nModClass = BitManipReadSigned(&tBuffer, 10);
			ptItemSave->dwInitSeed = BitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->dwItemSeed = BitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
		}
		ptItemSave->nId = ItemTblsFindItemIndexByCode(ptItemSave->dwItemCode);
		return BitManipGetBytesUsed(&tBuffer);
	}
	ptItemSave->wVersion = 0;
	if (ITEMSMaskFlags(ptItemSave->dwFlags, 65536))
	{
		ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
		ptItemSave->nLevelId = 1;
		BitManipReadSigned(&tBuffer, 10);
		ptItemSave->nId = ItemTblsFindItemIndexByCode(ITEMSAVE_EAR_CODE);
		ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
		ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
		ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
		ptItemSave->nModClass = BitManipReadSigned(&tBuffer, 10);
		ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
		ptItemSave->bEarLevel = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
		for (i = 0; i < 16; i++)
		{
			bChar = (BYTE)BitManipReadUnsigned(&tBuffer, 7);
			ptItemSave->szPlayerName[i] = bChar;
			if (!bChar)
				break;
		}
		ptItemSave->dwItemCode = ITEMSAVE_EAR_CODE;
		return ITEMSAVE_PACKED;
	}
	ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
	ptItemSave->bNumItemsAttached = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->nLevelId = (BYTE)BitManipReadUnsigned(&tBuffer, 12);
	nOldId = BitManipReadSigned(&tBuffer, 10);
	ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->bSpecMods = (BYTE)BitManipReadUnsigned(&tBuffer, 4);
	ptItemSave->nValue = BitManipReadSigned(&tBuffer, 20);
	ptItemSave->dwDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->dwMaxDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
	ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->nModClass = BitManipReadSigned(&tBuffer, 10);
	ptItemSave->dwInitSeed = BitManipReadUnsigned(&tBuffer, 32);
	ptItemSave->dwItemSeed = BitManipReadUnsigned(&tBuffer, 32);
	ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
	if (nOldId >= 0)
	{
		ptItemSave->nId = ItemTblsGetItemIndex(nOldId);
		ptStats = ItemTblsGetItemStats(ptItemSave->nId);
		if (ptStats != NULL)
		{
			ptItemSave->dwItemCode = ptStats->code;
			return ITEMSAVE_PACKED;
		}
	}
	ptItemSave->nId = -1;
	ptItemSave->dwItemCode = 0;
	return ITEMSAVE_PACKED;
}

static int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached);
static int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);


struct SAVEDITEM
{
 	DWORD		dwItemCode;
 	int			nModClass;
 	int			nLevelId;
 	DWORD		dwInitSeed;
 	DWORD		dwItemSeed;
};



int __fastcall PlrSaveReadItemRecords(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	SAVEDITEM atSeen[1024];
	ITEMSAVE tItemSave;
	UNIT *hParent;
	DWORD dwItem;
	WORD wCount;
	int nAttached, nInnerAttached, nInnerAttached2, nRead, nResult, nSeen, i, j;
	int nItemSize;

	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nRead = 4;
	nSize -= 4;
	nSeen = 0;
	for (dwItem = 0; dwItem < wCount; dwItem++)
	{
		memset(&tItemSave, 0, sizeof(tItemSave));
		if (*(WORD *)pbData != SAVE_TAG_ITEMS)
			return 14;
		pbData += 2;
		nItemSize = PlrSaveUnpackItem(&tItemSave, pbData);
		pbData += nItemSize;
		nSize -= nItemSize + 2;
		nRead += nItemSize + 2;
		for (j = 0; j < nSeen; j++)
		{
			if (tItemSave.dwItemCode == atSeen[j].dwItemCode && tItemSave.nModClass == atSeen[j].nModClass && tItemSave.nLevelId == atSeen[j].nLevelId && tItemSave.dwInitSeed == atSeen[j].dwInitSeed && tItemSave.dwItemSeed == atSeen[j].dwItemSeed)
				goto seen;
			atSeen[nSeen].dwItemCode = tItemSave.dwItemCode;
			atSeen[nSeen].nModClass = tItemSave.nModClass;
			atSeen[nSeen].nLevelId = tItemSave.nLevelId;
			atSeen[nSeen].dwInitSeed = tItemSave.dwInitSeed;
			atSeen[nSeen].dwItemSeed = tItemSave.dwItemSeed;
			nSeen++;
		}
		nAttached = 0;
		hParent = NULL;
		if (fCorpse)
		{
			nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				return nResult;
		}
		else
		{
			nResult = PlrMsgLoadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				continue;
		}
		for (i = 0; i < nAttached; i++)
		{
			memset(&tItemSave, 0, sizeof(tItemSave));
			if (*(WORD *)pbData != SAVE_TAG_ITEMS)
				return 14;
			pbData += 2;
			nItemSize = PlrSaveUnpackItem(&tItemSave, pbData);
			pbData += nItemSize;
			nSize -= nItemSize + 2;
			nRead += nItemSize + 2;
			if (fCorpse)
			{
				nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached);
				if (nResult)
					return nResult;
			}
			else
			{
				nResult = PlrMsgLoadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached2);
				if (nResult)
					return nResult;
			}
		}
		continue;
seen:
		for (i = 0; i < tItemSave.bNumItemsAttached; i++)
		{
			memset(&tItemSave, 0, sizeof(tItemSave));
			if (*(WORD *)pbData != SAVE_TAG_ITEMS)
				return 14;
			pbData += 2;
			nItemSize = PlrSaveUnpackItem(&tItemSave, pbData);
			pbData += nItemSize;
			nSize -= nItemSize + 2;
			nRead += nItemSize + 2;
		}
	}
	*pnRead = nRead;
	return 0;
}


static __inline BOOL PlrSaveEquipCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *ptInventory;
	int nLoc;
	int nPage;

	ptInventory = hUnit->ptInventory;
	nLoc = ITEMSGetCategory(hItem);
	if (!nLoc)
		return FALSE;
	if (!INVENTORYSetLocSlot(ptInventory, hItem, nLoc))
		return FALSE;
	nPage = 3;
	if (nLoc == BODYLOC_RARM_SWITCH || nLoc == BODYLOC_LARM_SWITCH)
		nPage = 4;
	if (!INVENTORYAddItem(ptInventory, hItem, nPage))
		return FALSE;
	ITEMSSetCategory(hItem, nLoc);
	UnitClearFlag0(hItem, 2);
	UnitSetMode(hItem, ITEMMODE_EQUIPPED);
	ITEMSDataSetPage(hItem, 255);
	ITEMSDataSetCmdFlags(hItem, 8, 1);
	UnitClearFlag0(hItem, UNITFLAG0_KEEP);
	(void)INVENTORYAddDeltaNode(ptInventory, hItem);
	UnitSetChanged(hUnit, 1);
	QuestsItemAcquired(ptGame, hUnit, hItem);
	return TRUE;
}

static int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;
	DWORD dwX, dwY;

	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
	if (hItem == NULL)
		return 13;
	switch (UnitGetMode(hItem))
	{
	case ITEMMODE_STORED:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
		UnitSetX(hItem, dwX);
		UnitSetY(hItem, dwY);
#line 402
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), FALSE, FALSE, NULL))
			return 13;
		break;
	case ITEMMODE_EQUIPPED:
		if (!PlrSaveEquipCorpseItem(ptGame, hUnit, hItem))
			return 13;
		break;
	case ITEMMODE_SOCKETED:
	{
		int nResult;

		if (!*phParent)
			return 13;
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!ITEMSModeSocketGem(ptGame, hUnit, UnitGetId(hItem), UnitGetId(*phParent), &nResult, FALSE, TRUE, FALSE))
			return 13;
		break;
	}
	default:
		return 13;
	}
	if (ptItemSave->bNumItemsAttached > 0)
		*phParent = hItem;
	*pnAttached = ptItemSave->bNumItemsAttached;
	return 0;
}

static int __fastcall PlrSaveLoadCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent);


int __fastcall PlrSaveReadItemBuffers(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	ITEMBRIEF tBrief;
	BYTE *pbStart;
	UNIT *hItem;
	UNIT *hParent;
	UNIT *hSocketed;
	int nCount, nUsed, nSockets, nResult, i, j;

	pbStart = pbData;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	nCount = *(WORD *)pbData;
	pbData += 2;
	for (i = 0; i < nCount; i++)
	{
		nResult = 0;
		ITEMSUnpackBrief(pbData, nSize - (pbData - pbStart), TRUE, &tBrief);
		if (tBrief.dwClassId == -1)
			return 14;
		hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize - (pbData - pbStart), TRUE, &tBrief, &nUsed, dwVersion);
		if (hItem == NULL && nUsed <= 0)
			return 14;
		pbData += nUsed;
		if (hItem != NULL)
		{
			INVENTORYModeOnItemLoaded(hItem);
			if (fCorpse)
				nResult = PlrSaveLoadCorpseItem(ptGame, hUnit, hItem, NULL);
			else
				nResult = PlrSaveLoadItem(ptGame, hUnit, hItem, NULL);
		}
		nSockets = tBrief.nSockets;
		hParent = hItem;
		if (nResult)
		{
			if (hItem != NULL)
				SUnitFree(ptGame, hItem);
			hParent = NULL;
		}
		for (j = 0; j < nSockets; j++)
		{
			ITEMSUnpackBrief(pbData, nSize - (pbData - pbStart), TRUE, &tBrief);
			hSocketed = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize - (pbData - pbStart), TRUE, &tBrief, &nUsed, dwVersion);
			if (hSocketed == NULL && nUsed <= 0)
				return 14;
			pbData += nUsed;
			if (hParent == NULL)
			{
				if (hSocketed != NULL)
					SUnitFree(ptGame, hSocketed);
			}
			else if (hSocketed != NULL)
			{
				INVENTORYModeOnItemLoaded(hSocketed);
				if (fCorpse)
					PlrSaveLoadCorpseItem(ptGame, hUnit, hSocketed, hParent);
				else
					PlrSaveLoadItem(ptGame, hUnit, hSocketed, hParent);
			}
		}

		if (hParent != NULL && (ITEMSDataGetFlags(hParent) & 67108864) && !ITEMSGetRuneWord(hParent))
			ITEMSModeDeleteItem(ptGame, hUnit, hParent);
	}
	if (pnRead)
		*pnRead = pbData - pbStart;
	return 0;
}


static int __fastcall PlrSaveLoadCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent)
{
	int nResult;

	switch (UnitGetMode(hItem))
	{
	case ITEMMODE_STORED:
		UnitSetMode(hItem, ITEMMODE_CURSOR);
#line 488
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), FALSE, FALSE, NULL))
			return 13;
		break;
	case ITEMMODE_EQUIPPED:
		if (!PlrSaveEquipCorpseItem(ptGame, hUnit, hItem))
			return 13;
		break;
	case ITEMMODE_SOCKETED:
		if (hParent == NULL)
			return 13;
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!ITEMSModeSocketGem(ptGame, hUnit, UnitGetId(hItem), UnitGetId(hParent), &nResult, FALSE, TRUE, FALSE))
			return 13;
		break;
	default:
		return 13;
	}
	return 0;
}


extern int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead);
__inline int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	if (dwVersion == 71)
		return PlrSaveReadItemRecords(ptGame, hUnit, pbData, dwVersion, nSize, fCorpse, pnRead);
	if (dwVersion < 72 || dwVersion > 96)
		return 1;
	return PlrSaveReadItemBuffers(ptGame, hUnit, pbData, dwVersion, nSize, fCorpse, pnRead);
}


static __inline int PlrSaveReadCorpse(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	CLIENT *ptClient;
	UNIT *hCorpse;
	int nItemsRead, nResult;

	*pnRead = 0;
	pbData += 12;
	nSize -= 12;
	hCorpse = SUnitCreate(UNIT_PLAYER, UnitGetClass(hUnit), 0, 0, ptGame, NULL, 1, 17, 0);
	if (hCorpse == NULL)
		return 8;
	hCorpse->dwFlags0 &= ~4;
#line 5207
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	SUnitSetClient(hCorpse, ptClient);
	UnitSetPlayerName(hCorpse, ClientGetName(ptClient));
	SUnitInitSeed(hCorpse, &ptGame->tSeed);
	StatsUnitSetActiveStateBit(hCorpse, STATE_PLAYERBODY, 1);
	hCorpse->dwFlags0 &= ~16;
	INVENTORYSetOwnerId(hCorpse->ptInventory, UnitGetId(hUnit));
	nItemsRead = 0;
	nResult = PlrSaveReadItems(ptGame, hCorpse, pbData, dwVersion, nSize, TRUE, &nItemsRead);
	if (nResult)
		return nResult;
	nSize = nItemsRead + 12;
	INVENTORYAppendTrackedNode(hUnit->ptInventory, UnitGetId(hCorpse), 0, 1);
	SCmdSendAllCorpse(ptGame, UnitGetId(hUnit), UnitGetId(hCorpse), 1);
	*pnRead = nSize;
	return 0;
}

int __fastcall PlrSaveReadCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	DWORD dwCorpse;
	WORD wCount;
	int nRead, nLength, nResult;

	*pnRead = 0;
	if (dwVersion < 71 || dwVersion > 96)
		return 1;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nSize -= 4;
	nRead = 4;
	for (dwCorpse = 0; dwCorpse < wCount; dwCorpse++)
	{
		nResult = PlrSaveReadCorpse(ptGame, hUnit, pbData, dwVersion, nSize, &nLength);
		if (nResult)
			return nResult;
		pbData += nLength;
		nSize -= nLength;
		nRead += nLength;
	}
	*pnRead = nRead;
	return 0;
}


__inline int __fastcall PlrSaveCalcOldMercExp(int nLevel, int nFactor)
{
	return (nLevel + 1) * nLevel * nFactor * 3;
}



int __fastcall PlrSaveGetOldMercExpFactor(WORD wHireId, int nLevel)
{
	switch (wHireId)
	{
	case 0:
	case 1:
		if (nLevel >= 49)
			return 400;
		return nLevel >= 25 ? 200 : 100;
	case 2:
	case 3:
		return nLevel >= 49 ? 440 : 220;
	case 4:
	case 5:
	case 12:
	case 13:
	case 14:
	case 21:
	case 23:
		return 480;
	case 6:
	case 7:
	case 8:
		if (nLevel >= 55)
			return 420;
		return nLevel >= 31 ? 210 : 105;
	case 9:
	case 10:
	case 11:
		return nLevel >= 55 ? 460 : 230;
	case 15:
	case 17:
		if (nLevel >= 61)
			return 440;
		return nLevel >= 37 ? 220 : 110;
	case 16:
		if (nLevel >= 61)
			return 260;
		return nLevel >= 37 ? 230 : 115;
	case 18:
	case 20:
		return nLevel >= 61 ? 460 : 230;
	case 19:
		return nLevel >= 61 ? 480 : 240;
	case 22:
		return 500;
	case 24:
	case 25:
		if (nLevel >= 75)
			return 880;
		return nLevel >= 42 ? 440 : 220;
	case 26:
	case 27:
		return nLevel >= 75 ? 920 : 460;
	default:
		return 960;
	}
}

DWORD __fastcall PlrSaveConvertMercExperience(GAME *ptGame, WORD wHireId, DWORD dwExperience)
{
	HIRELINGTXT *ptMercStats;
	DWORD dwNew;
	int nLevel;

	nLevel = 1;
	while (1)
	{
		dwNew = PlrSaveCalcOldMercExp(nLevel + 1, PlrSaveGetOldMercExpFactor(wHireId, nLevel + 1));
		if (dwNew > dwExperience || nLevel + 1 >= 99)
			break;
		nLevel++;
	}
	ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, wHireId, nLevel);
	if (ptMercStats != NULL)
	{
		dwNew = MonsterKillsLogCalcExperience(nLevel, ptMercStats->exp_lvl);
		if (dwNew > dwExperience)
			return dwNew;
	}
	return dwExperience;
}
extern int PlrSaveReadIntro(UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int *pnRead);



static __inline int PlrSaveReadHireling(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nMaxLength, int *pnRead)
{
	THIREABLESAVEEX *ptHire;
	HIRELINGTXT *ptMercStats;
	PETDATA tData;
	UNIT *hPet;
	BYTE *pbItems;
	DWORD dwDead;
	DWORD dwExperience;
	int nLevel, nNext, nMaxLevel, nItemsRead, nResult;
	DWORD dwSeed;
	WORD wHire;

	*pnRead = 0;
	if (dwVersion == 71)
	{
		if (*(WORD *)pbData != SAVE_TAG_ITEMS)
			return 14;
		dwSeed = *(DWORD *)(pbData + 2);
		if (dwSeed)
		{
			wHire = *(WORD *)(pbData + 6);
			if (wHire)
				SUnitNpcRestoreHire(ptGame, hUnit, wHire, dwSeed, 65535, 0, FALSE);
		}
		*pnRead = 8;
		return 0;
	}
	if ((DWORD)nMaxLength < 1)
	{
		ErrorManagerLog("Premature end of save data.");
		return 14;
	}
	if (!*pbData)
	{
		*pnRead = 1;
		return 0;
	}
	*pnRead = 0;
	if (nMaxLength < sizeof(THIREABLESAVEEX))
	{
		ErrorManagerLog("Premature end of save data.");
		return 14;
	}
	ptHire = (THIREABLESAVEEX *)pbData;
	pbItems = pbData + sizeof(THIREABLESAVEEX);
	dwDead = ptHire->dwFlags & 65536;
	ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, ptHire->wHireId, 1);
	if (ptMercStats == NULL)
	{
		ErrorManagerLog("Unable to load merc.");
		return 14;
	}
	if (dwVersion <= 89)
		ptHire->dwExperience = PlrSaveConvertMercExperience(ptGame, ptHire->wHireId, ptHire->dwExperience);
	ptHire->wName += ptMercStats->wNameFirst;
	if (ptHire->wName > ptMercStats->wNameLast)
		ptHire->wName = ptMercStats->wNameFirst;
	hPet = SUnitNpcRestoreHire(ptGame, hUnit, ptHire->wName, ptHire->dwSeed, ptHire->wHireId, ptMercStats->Class, dwDead);
	if (hPet == NULL)
	{
		*pnRead = pbItems - pbData;
		return 0;
	}
	tData.dwSeed = ptHire->dwSeed;
	tData.dwHireId = ptHire->wName;
	tData.dwField08New = ptHire->wHireId;
	PlayerPetsSetData(hUnit, 7, UnitGetId(hPet), &tData);
	StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nMaxLevel = DataTblsGetMaxLevel(0);
	nLevel = 1;
	dwExperience = ptHire->dwExperience;
	if ((DWORD)StatsUnitGetValue(hPet, STATS_EXPERIENCE, 0) < dwExperience)
		StatsUnitSetValue(hPet, STATS_EXPERIENCE, dwExperience, 0);
	SUnitMsgUnitStat(hPet, STATS_EXPERIENCE, dwExperience);
	while (1)
	{
		ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, ptHire->wHireId, nLevel);
#line 5542
		D2ASSERT(ptMercStats);
		nNext = nLevel + 1;
		if (nNext > nMaxLevel || dwExperience < (DWORD)MonsterKillsLogCalcExperience(nNext, ptMercStats->exp_lvl))
			break;
		nLevel = nNext;
	}
	MonsterAIHirelingLevelUp(ptGame, hUnit, hPet, nLevel);
	if (hPet->ptInventory == NULL)
		INVENTORYCreate(NULL, hPet);
	if (dwDead)
	{
		PlayerPetsRemoveUnit(ptGame, hUnit, hPet);
		hPet->dwFlags0 |= 65536;
		SUnitSetMode(ptGame, hPet, MONMODE_DEAD);
		MonsterRemoveEvents(ptGame, hPet);
	}
	nMaxLength -= pbItems - pbData;
	nResult = PlrSaveReadItems(ptGame, hPet, pbItems, dwVersion, nMaxLength, FALSE, &nItemsRead);
	if (nResult != 0)
		return nResult;
	pbItems += nItemsRead;
	ITEMSModeCheckEquipment(ptGame, hPet, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hPet, FALSE);
	StatsUnitSetValue(hPet, STATS_HITPOINTS, StatsUnitCalcMaxHp(hPet), 0);
	MonsterAIHirelingSendStats(ptGame, hUnit, 1);
	*pnRead = pbItems - pbData;
	return 0;
}

static __inline int PlrSaveReadHotkeys(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	SAVEHOTKEY *ptKey;
	CLIENT *ptClient;
	DWORD *pdwSwap;
	DWORD dwLeft, dwRight;
	int nSkill, i;

	*pnRead = 0;
#line 5607
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	if (ptClient == NULL)
		return 0;
	*pnRead = 8 * sizeof(SAVEHOTKEY);
	if (dwVersion <= 72)
		return 0;
	for (i = 8, ptKey = (SAVEHOTKEY *)pbData; i < 16; i++, ptKey++)
	{
		nSkill = ptKey->bSkill;
		if (nSkill >= 156 && nSkill <= 216)
			nSkill += 65;
		else if (nSkill == 255)
			nSkill = -1;
		ClientSetPair(ptClient, i, nSkill, ptKey->bHand, -1);
	}
	if (dwVersion > 81)
	{
		pdwSwap = (DWORD *)(pbData + *pnRead);
		dwLeft = pdwSwap[0];
		dwRight = pdwSwap[1];
		UnitSetPlayerSwapLeftSkill(hUnit, dwLeft, -1);
		UnitSetPlayerSwapRightSkill(hUnit, dwRight, -1);
		*pnRead += 8;
	}
	return 0;
}
int __fastcall PlrSaveReadCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	DWORD dwVersion, dwField1e, dwUnused, dwLeftSkillId, dwRightSkillId;
	BOOL fNew;
	int nRead, nResult, nLife, nMana;
	int nGold, nBank;
	int nClass;
	int nLevel;
	int nLevelExp;
	BYTE *pbCur;

	hUnit = NULL;
	*phUnit = NULL;
	if (nSize < sizeof(SAVEHEADER))
		return 9;
	nResult = PlrSaveReadHeader(ptGame, ptClient, pbData, &hUnit, &fNew, &dwVersion, &dwField1e, &dwUnused, &dwLeftSkillId, &dwRightSkillId, &nRead);
	if (nResult != 0)
		return nResult;
	if (fNew != FALSE)
		return PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
	*phUnit = hUnit;
	nSize -= nRead;
	pbCur = pbData + nRead;
	nResult = PlrSaveReadQuests(hUnit, pbCur, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadWaypoints(hUnit, pbCur, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadIntro(hUnit, pbCur, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadStats(ptGame, hUnit, pbCur, 16, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nGold = StatsUnitGetValue(hUnit, STATS_GOLD, 0);
	if (nGold < 0 || nGold > UnitCalcGoldLimit(hUnit))
		UnitStatSet(hUnit, STATS_GOLD, 0);
	nBank = StatsUnitGetValue(hUnit, STATS_GOLDBANK, 0);
	if (nBank < 0 || nBank > UnitCalcGoldBankLimit(hUnit))
		UnitStatSet(hUnit, STATS_GOLDBANK, 0);
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadSkills(ptGame, ptClient, hUnit, pbCur, dwUnused, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	ArenaUnitAlwaysFalse(ptGame, hUnit);
	if (dwLeftSkillId != 0)
		SkillsSetCurrent(hUnit, TRUE, dwLeftSkillId, -1);
	if (dwRightSkillId != 0)
		SkillsSetCurrent(hUnit, FALSE, dwRightSkillId, -1);
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = dwLeftSkillId;
	ptPlrInfo->dwRightSkillId = dwRightSkillId;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadItems(ptGame, hUnit, pbCur, dwVersion, nSize, FALSE, &nRead);
	if (nResult != 0)
		goto lbDone;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadCorpses(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
	if (nResult != 0)
		goto lbDone;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadHireling(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
	if (nResult != 0)
		goto lbDone;
	nSize -= nRead;
	pbCur += nRead;
	nRead = 0;
	PlrSaveReadHotkeys(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
lbDone:
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	StatsUnitSetValue(hUnit, STATS_MANA, nMana, 0);
	StatsUnitSetValue(hUnit, STATS_ATTACKRATE, 100, 0);
	StatsUnitSetValue(hUnit, STATS_VELOCITYPERCENT, 100, 0);
	StatsUnitSetValue(hUnit, STATS_OTHER_ANIMRATE, 100, 0);
	nClass = UnitGetClass(hUnit);
	nLevel = StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0);
	nLevelExp = DataTblsGetExperience(nClass, nLevel);
	StatsUnitSetValue(hUnit, STATS_NEXTEXP, nLevelExp, 0);
	if (ClientsGetWeaponSwitch(ptClient) != FALSE)
		SCmdSendWeaponSwitch(ptClient);
	return 0;
}


static int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	PLRINFO *ptPlrInfo;
	CHARSTATSTXT *ptRec;
	UNIT *hUnit;
	BYTE bAct;

	ClientMarkNew(ptClient);
	DWORD dwClass = ClientGetClass(ptClient);
	hUnit = SUnitCreate(UNIT_PLAYER, dwClass, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
	bAct = ClientGetAct(ptClient);
	PlrEvalInit(ptGame, hUnit, bAct);
	PlayerAddStartItems(hUnit, ptGame, bAct);
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = 0;
	ptPlrInfo->dwRightSkillId = 0;

	if (!bAct)
	{
		ptRec = CharStatsGetRec(UnitGetClass(hUnit));
		if (ptRec != NULL && ptRec->StartSkill && SkillsFindByKeyAnyItem(hUnit, ptRec->StartSkill))
		{
			SkillsSetCurrent(hUnit, FALSE, ptRec->StartSkill, -1);
			ptPlrInfo->dwRightSkillId = ptRec->StartSkill;
		}
	}
	QuestsPlayerStarted(ptGame, hUnit, TRUE);
	*phUnit = hUnit;
	return 0;
}




struct SAVEVERSIONHEAD
{
	DWORD dwMagic;
	DWORD dwVersion;
};

extern int PlrSaveReadAnyCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
__inline int PlrSaveReadAnyCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	SAVEVERSIONHEAD tHead;

	if (nSize < sizeof(tHead))
		return 9;
	memcpy(&tHead, pbData, sizeof(tHead));
	if (tHead.dwMagic != 0xAA55AA55)
		return 9;
	if (tHead.dwVersion <= 91)
		return PlrSaveReadCharacter(ptGame, ptClient, pbData, nSize, phUnit, dwArg2, dwArg3, dwArg4);
	return PlrSave2LoadCharacter(ptGame, ptClient, pbData, nSize, phUnit, dwArg2, dwArg3, dwArg4);
}

int __fastcall PlrSaveLoadFile(GAME *ptGame, CLIENT *ptClient, const char *pszName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	char szFile[500];
	char szPath[1024];
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	UNIT *hUnit;
	FILE *pFile;
	DWORD dwRead;
	int nResult;

	nResult = 0;
	hUnit = NULL;
	*phUnit = NULL;
	SafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2s", szPath, pszName);
	pFile = fopen(szFile, "rb");
	if (pFile != NULL)
	{
		dwRead = fread(abBuffer, 1, SAVE_BUFFER_SIZE, pFile);
		fclose(pFile);
		if (dwRead)
		{
			nResult = PlrSaveReadAnyCharacter(ptGame, ptClient, abBuffer, dwRead, &hUnit, dwArg2, dwArg3, dwArg4);
			if (nResult != 0)
				return nResult;
		}
	}
	*phUnit = hUnit;
	if (hUnit == NULL)
		nResult = 14;
	return nResult;
}

static __inline BOOL PlrSaveIsClientGame(GAME *ptGame)
{
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		return TRUE;
	return FALSE;
}

static __inline int PlrSaveReadFromClient(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	BYTE *pbBuffer;
	int nUsed, nResult;

	*phUnit = NULL;
	pbBuffer = ClientGetBuffer(ptClient);
	nUsed = ClientGetBufferUsed(ptClient);
	if (!nUsed)
		return 14;
	nResult = PlrSaveReadAnyCharacter(ptGame, ptClient, pbBuffer, nUsed, phUnit, dwArg2, dwArg3, dwArg4);
	if (nResult)
	{
		*phUnit = NULL;
		return nResult;
	}
	if (*phUnit)
	{
		if (PlrSaveIsClientGame(ptGame))
			ClientFreeBuffer(ptClient);
		QuestsPlayerStarted(ptGame, *phUnit, FALSE);
	}
	return 0;
}

static __inline int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	UNIT *hUnit;
	int nResult;

	hUnit = NULL;
	nResult = PlrSaveLoadFile(ptGame, ptClient, szName, &hUnit, dwArg2, dwArg3, dwArg4);
	if (hUnit != NULL)
		QuestsPlayerStarted(ptGame, hUnit, FALSE);
	*phUnit = hUnit;
	return nResult;
}


int __fastcall PlrSaveLoadCharacter(GAME *ptGame, CLIENT *ptClient, char *szName, DWORD dwArg, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	int nResult;

	if (PlrSaveIsClientGame(ptGame) || ptEventCallbackTable != NULL)
	{
		if (dwArg)
			nResult = PlrSaveReadFromClient(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
		else
			nResult = PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
	}
	else
	{
		if (dwArg)
			nResult = PlrSaveReadFromDisk(ptGame, ptClient, szName, phUnit, dwArg2, dwArg3, dwArg4);
		else
			nResult = PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
	}
	if (nResult)
		return nResult;
	if (!*phUnit)
		return 14;
	SkillsRefreshUnit(*phUnit);
	return 0;
}
