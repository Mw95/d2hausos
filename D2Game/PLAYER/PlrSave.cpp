#include <windows.h>
#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\D2Game\\PLAYER\\PlrSave.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../OBJECTS/ObjMode.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrMsg.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a4q3.h"
#include "../QUESTS/a2q3.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/Skills.h"
#include "FogImports.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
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
#define IMODE_STORED			0
#define IMODE_EQUIP				1
#define IMODE_INBELT			2
#define IMODE_ONCURSOR			4
#define IMODE_SOCKETED			6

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
 	BYTE		abWaypoints[3][24];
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

DWORD __fastcall ClientGetClass(CLIENT *ptClient);
void __fastcall ClientSetClass(CLIENT *ptClient, DWORD dwClass);
void __fastcall ClientSetFlags(CLIENT *ptClient, WORD wFlags);
void __fastcall ClientSetPlayerUnit(CLIENT *ptClient, UNIT *hUnit);
BYTE __fastcall ClientGetCharTemplate(CLIENT *ptClient);
BYTE * __fastcall ClientGetBuffer(CLIENT *ptClient);
int __fastcall ClientGetBufferUsed(CLIENT *ptClient);
void __fastcall ClientSetBuffer(CLIENT *ptClient, const BYTE *pbData, int nSize);
DWORD __fastcall CRCCompute(const BYTE *pbData, DWORD dwSize);
void __fastcall ClientSetDataSending(CLIENT *ptClient);
void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, int *pnSkillId, DWORD *pdwHand, DWORD *pdwItemId);
void __fastcall ClientMarkNew(CLIENT *ptClient);
void __fastcall ClientSetGuildField(CLIENT *ptClient, WORD wValue);
void __fastcall ClientSetGuildTag(CLIENT *ptClient, const DWORD *pdwValue);
void __fastcall ClientSetGuildName(CLIENT *ptClient, const char *pszValue);
void __fastcall ClientSetGuildEmblem(CLIENT *ptClient, BYTE bEmblemIcon, BYTE bEmblemColor1, BYTE bEmblemColor2);
void __fastcall SCmdSendSkill(UNIT *hUnit, WORD wSkill, BYTE bSkillLevel, BYTE bRemove);
void __fastcall SCmdSendSystemMsg(CLIENT *ptClient, const SCMDSYSTEMMSG *pSystemMsg);
void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue);
void __fastcall SCmdSendAllCorpse(GAME *ptGame, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd);
void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct);
void __fastcall PlrIntroGetMetBits(PLRINTRO *ptIntro, DWORD *pdwBits);
void __fastcall PlrIntroGetIntroducedBits(PLRINTRO *ptIntro, DWORD *pdwBits);
void __fastcall PlrIntroSetMetBits(PLRINTRO *ptIntro, const DWORD *pdwBits);
void __fastcall PlrIntroSetIntroducedBits(PLRINTRO *ptIntro, const DWORD *pdwBits);
UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave);
BYTE __fastcall ClientsGetWeaponSwitch(CLIENT *ptClient);
void __fastcall ClientsSetWeaponSwitch(CLIENT *ptClient, BYTE bSwitch);
void __fastcall SCmdSendWeaponSwitch(CLIENT *ptClient);
BOOL __fastcall ArenaUnitAlwaysFalse(GAME *ptGame, UNIT *hUnit);
void __fastcall PlayerPetsSetData(UNIT *hPlayer, int eType, DWORD dwUnitId, PETDATA *ptData);
void __fastcall PlayerPetsRemoveUnit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);
void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue);
UNIT *__fastcall SUnitNpcRestoreHire(GAME *ptGame, UNIT *hPlayer, WORD wHire, DWORD dwSeed, WORD wHireId, DWORD dwHireClass, BOOL fDead);
void __fastcall MonsterRemoveEvents(GAME *ptGame, UNIT *hUnit);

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
UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, ITEMBRIEF *ptBrief, int *pnUsed, int nVersion);

struct HIRELINGTXT
{
 	int			id;
 	int			Class;
 	BYTE		unobserved_08[28 - 8];
 	int			exp_lvl;
 	BYTE		unobserved_20[328 - 32];
 	WORD		wNameFirst;
 	WORD		wNameLast;
};
typedef struct HIRELINGTXT HIRELINGTXT;

DWORD gdwPlrSaveEnabled = 1;

static const int sganSkillFirst[7] = { 6, 36, 66, 96, 126, 221, 251 };
static const int sganSkillCount[7] = { 30, 30, 30, 30, 30, 30, 30 };

#line 145
int __fastcall PlrMsgLoadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;

	if (pnAttached)
		*pnAttached = 0;
	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
	if (!hItem)
		return 12;
	switch (hItem->dwMode)
	{
	case IMODE_STORED:
	{
		DWORD dwX, dwY;
		BYTE bWidth, bHeight;

		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
		D2CommonITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
		D2CommonUnitSetX(hItem, dwX);
		D2CommonUnitSetY(hItem, dwY);
#line 173
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), FALSE, TRUE, NULL))
			return 12;
		break;
	}
	case IMODE_EQUIP:
	{
		int nResult;

		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModeEquipCursorItem(ptGame, hUnit, hItem->dwId, ptItemSave->bLocation, TRUE, &nResult))
			return 12;
		break;
	}
	case IMODE_INBELT:
	{
		int nResult;

		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		D2CommonUnitSetX(hItem, ptItemSave->dwX);
		D2CommonUnitSetY(hItem, ptItemSave->dwY);
		if (!ITEMSModePutInBelt(ptGame, hUnit, hItem->dwId, ptItemSave->dwX, FALSE, &nResult))
			return 12;
		break;
	}
	case IMODE_ONCURSOR:
		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		D2CommonINVENTORYSetCursorItem(hUnit->ptInventory, hItem);
		if (!ITEMSModeSetHandItem(ptGame, hUnit, hItem))
			return 12;
		break;
	case IMODE_SOCKETED:
	{
		int nResult;

		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		if (!*phParent)
			return 12;
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, (*phParent)->dwId, &nResult, FALSE, TRUE, FALSE))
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

UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave)
{
	ITEMCREATE tCreate;
	UNIT *hItem;
	int i;

	for (i = 0; i < (int)(sizeof(tCreate) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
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
	if (!hItem)
		return hItem;
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptItemSave->nModClass);
	((void (__stdcall *)(UNIT *, BYTE))D2CommonITEMSDataSetPageRaw)(hItem, ptItemSave->bPage);
	return hItem;
}

int __fastcall PlrSaveLoadItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent)
{
	int nResult;

	switch (hItem->dwMode)
	{
	case IMODE_STORED:
		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
#line 265
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), FALSE, TRUE, NULL))
			return 12;
		break;
	case IMODE_EQUIP:
		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModeEquipCursorItem(ptGame, hUnit, hItem->dwId, D2CommonITEMSGetCategory(hItem), TRUE, &nResult))
			return 12;
		break;
	case IMODE_INBELT:
		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModePutInBelt(ptGame, hUnit, hItem->dwId, D2CommonUnitGetX(hItem), FALSE, &nResult))
			return 12;
		break;
	case IMODE_ONCURSOR:
		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		D2CommonINVENTORYSetCursorItem(hUnit->ptInventory, hItem);
		if (!ITEMSModeSetHandItem(ptGame, hUnit, hItem))
			return 12;
		break;
	case IMODE_SOCKETED:
		D2CommonUnitSetMode(hItem, IMODE_ONCURSOR);
		if (!hParent)
			return 12;
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, hParent->dwId, &nResult, FALSE, FALSE, FALSE))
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

#line 309
int __fastcall PlrSavePackItem(GAME *ptGame, UNIT *hItem, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	if (!hItem)
		return 0;
	if (hItem->dwFlags & 32768)
		return 0;
	if (!fTrade && fLeaving && !((BOOL (__fastcall *)(GAME *, UNIT *))GameReturnTrue)(ptGame, hItem))
		return 0;
	return D2CommonITEMSPackItem(hItem, pbBuffer, nSize, TRUE, TRUE, FALSE);
}

#line 302
#define UnitGetStats(hUnit)	((hUnit)->hStats)

#line 320
static __inline int PlrSaveCountItems(void *hInventory)
{
	int nCount;
	void *ptNode;
	UNIT *hItem;

	nCount = 0;
	if (!hInventory)
		return 0;
	if (D2CommonINVENTORYGetCursorItem(hInventory))
		nCount = 1;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; )
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (hItem)
			nCount++;
	}
	return nCount;
}

int __fastcall PlrSavePackItems(GAME *ptGame, void *hInventory, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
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

	pbStart = pbBuffer;
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	*(WORD *)pbBuffer = SAVE_TAG_ITEMS;
	pbBuffer += sizeof(WORD);
	wCount = (WORD)PlrSaveCountItems(hInventory);
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	pwCount = (WORD *)pbBuffer;
	*pwCount = wCount;
	pbBuffer += sizeof(WORD);
	if (!hInventory)
		return pbBuffer - pbStart;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		bLocation = D2CommonITEMSGetCategory(hItem);
		if (D2CommonINVENTORYNodeGetCategory(ptNode) == 3 && (bLocation == 4 || bLocation == 5))
			continue;
		nLength = PlrSavePackItem(ptGame, hItem, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
		pbBuffer += nLength;
		if (!nLength && wCount > 0)
			wCount--;
	}
	hFirst = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
	hLeft = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
	hRight = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
	if (hFirst)
	{
		if (hLeft == hFirst)
		{
			nLength = PlrSavePackItem(ptGame, hLeft, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
			if (hRight)
			{
				nLength = PlrSavePackItem(ptGame, hRight, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
				pbBuffer += nLength;
				if (!nLength && wCount > 0)
					wCount--;
			}
		}
		else
		{
			nLength = PlrSavePackItem(ptGame, hRight, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
			if (hLeft)
			{
				nLength = PlrSavePackItem(ptGame, hLeft, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
				pbBuffer += nLength;
				if (!nLength && wCount > 0)
					wCount--;
			}
		}
	}
	else
	{
		if (hLeft)
		{
			nLength = PlrSavePackItem(ptGame, hLeft, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
		}
		if (hRight)
		{
			nLength = PlrSavePackItem(ptGame, hRight, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
		}
	}
	hItem = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
	if (hItem)
	{
		nLength = PlrSavePackItem(ptGame, hItem, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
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

	if (fTrade && hUnit->eType == UNIT_PLAYER)
	{
		nLength = PlrTradeCopyItems(hUnit, pbBuffer, nSize);
		if (nLength)
			return nLength;
	}
	pInventory = hUnit->ptInventory;
	return PlrSavePackItems(ptGame, pInventory, pbBuffer, nSize, fTrade, fLeaving);
}

static int sgnPlrSaveUnchanged = 0;
static int sgnPlrSaveWritten = 0;

static __inline int PlrSaveWriteBuffer(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, BOOL fTrade, BOOL fLeaving)
{
	int nLength;

	nLength = 0;
	PlrSave2WriteCharacter(ptGame, hUnit, pbBuffer, &nLength, SAVE_BUFFER_SIZE, fTrade, fLeaving);
	return nLength;
}

BOOL __fastcall PlrSaveToDatabase(GAME *ptGame, UNIT *hUnit, const char *pszName, const char *pszAccount, BOOL fTrade, DWORD dwTokenResult, DWORD dwDatabase, BOOL fLeaving)
{
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	int nLength;
	CLIENT *ptClient;
	DWORD dwOldChecksum;
	DWORD dwChecksum;
	BOOL fSame;
	DWORD dwPermille;
	BYTE *pbData;
	int nUsed;
	int i;

	if (!gdwPlrSaveEnabled)
		return FALSE;
	nLength = PlrSaveWriteBuffer(ptGame, hUnit, abBuffer + 2, fTrade, fLeaving);
	if (nLength <= 0)
	{
#line 1766
		D2FATAL("Unable to save player to stream.\n");
	}
	nLength += 2;
	*(WORD *)abBuffer = (WORD)nLength;
#line 1788
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwOldChecksum = ClientGetChecksum(ptClient);
	dwChecksum = CRCCompute(abBuffer + 2, nLength - 2);
	fSame = dwChecksum == dwOldChecksum;
	if (fSame)
	{
		pbData = ClientGetBuffer(ptClient);
		nUsed = ClientGetBufferUsed(ptClient);
#line 1798
		D2ASSERT(pbData != NULL);
		if (nUsed != nLength - 2)
			fSame = FALSE;
		else
		{
			for (i = 0; i < nUsed; i++)
			{
				if (pbData[i] != abBuffer[i + 2])
				{
					fSame = FALSE;
					break;
				}
			}
		}
		if (!fSame)
			GameLog(6, "[SAVE]       *** '%s' len=%d: checksums matched but data didn't ***", pszName, nLength - 2);
		else
		{
			sgnPlrSaveUnchanged++;
			if (ptEventCallbackTable && ptEventCallbackTable->fpRelockDatabaseCharacter)
				((void (__fastcall *)(DWORD *, const char *, const char *))ptEventCallbackTable->fpRelockDatabaseCharacter)(&dwDatabase, pszName, pszAccount);
			GameLog(6, "[SAVE]       '%s' did not change but was re-locked", pszName);
			ClientSetDatabase(ptClient, dwDatabase);
			return FALSE;
		}
	}
	sgnPlrSaveWritten++;
	dwPermille = sgnPlrSaveWritten * 1000 / (sgnPlrSaveUnchanged + sgnPlrSaveWritten);
	GameLog(6, "[SAVE]       '%s' len=%d cksum:%08X->%08X (%d.%d%%)", pszName, nLength - 2, dwOldChecksum, dwChecksum, dwPermille / 10, dwPermille % 10);
	ClientSetDatabase(ptClient, dwDatabase);
	ClientSetChecksum(ptClient, dwChecksum);
	if (ptEventCallbackTable)
	{
		if (ptEventCallbackTable->fpSaveDatabaseCharacter)
		{
#line 1858
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpSaveDatabaseCharacter), "ptEventCallbackTable->fpSaveDatabaseCharacter");
			((PFNSAVEDATABASECHARACTER)ptEventCallbackTable->fpSaveDatabaseCharacter)(&dwDatabase, pszName, pszAccount, abBuffer, nLength, dwTokenResult);
			ClientSetBuffer(ptClient, abBuffer + 2, nLength - 2);
			ClientSetDatabase(ptClient, dwDatabase);
		}
	}
	return TRUE;
}

#line 1875
extern void __fastcall PlrSaveToFile(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, BOOL fTrade);
__inline void __fastcall PlrSaveToFile(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, BOOL fTrade)
{
	char szFile[500];
	char szPath[1024];
	FILE *pFile;
	int nLength;

	if (!gdwPlrSaveEnabled)
		return;
	FogSafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2s", szPath, pszName);
	nLength = PlrSaveWriteBuffer(ptGame, hUnit, pbBuffer, fTrade, FALSE);
	if (nLength <= 0)
		return;
	pFile = fopen(szFile, "wb");
	if (pFile)
	{
		fwrite(pbBuffer, nLength, 1, pFile);
		fclose(pFile);
		return;
	}
	FogErrorManagerLog("Unable to open player save file %s", szFile);
}

extern void __fastcall PlrSaveToClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BYTE *pbBuffer, BOOL fTrade);
__inline void __fastcall PlrSaveToClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BYTE *pbBuffer, BOOL fTrade)
{
	int nLength;

	if (ClientGetBuffer(ptClient))
		ClientFreeBuffer(ptClient);
	nLength = PlrSaveWriteBuffer(ptGame, hUnit, pbBuffer, fTrade, FALSE);
#line 1926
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

	if (!hUnit)
		return FALSE;
	hUnit->dwFlags &= ~2;
	if (D2CommonStatsGetState(hUnit, 7))
		FogErrorManagerLog("[SAVE ERROR] Tried to save a dead body!\n");
	fTrade = FALSE;
	dwType = 6;
	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
		fTrade = TRUE;
#line 1975
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	ClientGetAccount(ptClient, szAccount);
	ClientGetTokenResult(ptClient, &dwTokenResult);
	ClientGetDatabase(ptClient, &dwDatabase);
	bResult = TRUE;
	if (ptGame->bGameType != 1 && ptGame->bGameType != 2)
	{
		if (ptEventCallbackTable)
			bResult = PlrSaveToDatabase(ptGame, hUnit, pszName, szAccount, fTrade, dwTokenResult, dwDatabase, fLeaving);
		else
			PlrSaveToFile(ptGame, hUnit, pszName, abBuffer, fTrade);
	}
	else
		PlrSaveToClient(ptGame, hUnit, ptClient, abBuffer, fTrade);
	return bResult;
}

static void __fastcall PlrSaveAttachUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	PLRINFO *ptPlrInfo;

	ClientSetPlayerUnit(ptClient, hUnit);
	SUnitSetClient(hUnit, ptClient);
	D2CommonUnitSetPlayerName(hUnit, ClientGetName(ptClient));
	SUnitInitSeed(hUnit, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
	D2CommonUnitSetMode(hUnit, 1);
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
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

	*pnRead = 0;
	memcpy(&tSaveHeader, pbData, sizeof(tSaveHeader));
	ClientSetFlags(ptClient, 0);
	if (tSaveHeader.dwMagic != SAVE_MAGIC)
	{
		if (!ptEventCallbackTable)
			goto lbOne;
		*pfNew = TRUE;
		return 0;
	}
	if (tSaveHeader.wSize != sizeof(tSaveHeader))
	{
		if (ptEventCallbackTable)
		{
			*pfNew = TRUE;
			return 0;
		}
		return 14;
	}
	*pdwVersion = tSaveHeader.dwVersion;
	switch (tSaveHeader.dwVersion)
	{
	case 71:
	case 72:
	case 73:
	case 80:
	case 81:
	case 82:
	case 83:
	case 84:
	case 85:
	case 86:
	case 87:
	case 88:
	case 89:
	case 90:
	case 91:
	case 92:
		break;
	default:
		if (ptEventCallbackTable)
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
			FogErrorManagerLog("[PLAYER LOAD]  Error Loading:%s  Error:SYSERROR_NOTEXPANSIONGAME\n", ClientGetName(ptClient));
			return 24;
		}
	}
	else if (ptGame->fExpansion)
	{
		FogErrorManagerLog("[PLAYER LOAD]  Error Loading:%s  Error:SYSERROR_EXPANSIONGAME\n", ClientGetName(ptClient));
		return 23;
	}
	if (dwFlags & 4)
	{
		if (dwFlags & 8)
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
	ClientsSetWeaponSwitch(ptClient, (BYTE)(tSaveHeader.dwFlags >> 13) & 1);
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
	*pdwField1c = 319;
	if (tSaveHeader.wField1e > 16 || tSaveHeader.wField1c > 319)
	{
		if (ptEventCallbackTable)
		{
			*pfNew = TRUE;
			return 0;
		}
		goto lbOne;
	}
	if (tSaveHeader.wField1e != 16)
		*pdwField1e = tSaveHeader.wField1e;
	if (tSaveHeader.wField1c != 319)
		*pdwField1c = tSaveHeader.wField1c;
	for (i = 0; i < 8; i++)
	{
		nSkill = tSaveHeader.abHotkeys[i][0];
		if (nSkill >= 156 && nSkill < 217)
			nSkill += 65;
		else if (nSkill == 255)
			nSkill = -1;
		ClientSetPair(ptClient, i, nSkill, tSaveHeader.abHotkeys[i][1], -1);
	}
	nSkill = tSaveHeader.bLeftSkillId;
	if (nSkill >= 156 && nSkill < 217)
		nSkill += 65;
	else if (nSkill == 255)
		nSkill = -1;
	*pdwLeftSkillId = nSkill;
	nSkill = tSaveHeader.bRightSkillId;
	if (nSkill >= 156 && nSkill < 217)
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

extern int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, int *pnRead);
__inline int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, int *pnRead)
{
	SAVEQUESTS tQuests;
	SAVEQUESTS *ptQuests;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	memcpy(&tQuests, pbData, sizeof(tQuests));
	ptQuests = &tQuests;
	if (ptQuests->dwTag != 560951127 || ptQuests->dwField04 != 6)
		return 2;
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	for (i = 0; i < 3; i++)
		D2CommonQuestRecordCopyAndSweep(ptPlrInfo->apQuestRecords[i], ptQuests->abQuests[i], 96, 1);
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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if (ptWaypoints->wTag != 21335)
		return 3;
	for (i = 0; i < 3; i++)
	{
		if (*(WORD *)ptWaypoints->abWaypoints[i] == 258 || *(WORD *)ptWaypoints->abWaypoints[i] == 257 || *(WORD *)ptWaypoints->abWaypoints[i] == 0)
			D2CommonWaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], ptWaypoints->abWaypoints[i]);
		else
			return 3;
	}
	*pnRead = sizeof(tWaypoints);
	return 0;
}

int __fastcall PlrSaveReadStats(GAME *ptGame, UNIT *hUnit, const BYTE *pbData, int nStats, DWORD dwVersion, int *pnRead)
{
	const int *pnValue;
	int nCount, i;

	*pnRead = 0;
	if (*(const WORD *)pbData != 26215)
		return 4;
	pbData += 2;
	pnValue = (const int *)(pbData + 3);
	nCount = 0;
	for (i = 0; i < nStats; i++)
	{
		if (pbData[i / 8] & (1 << (i & 7)))
		{
			nCount++;
			D2CommonStatsUnitSetValue(hUnit, i, *pnValue++);
		}
		else
			D2CommonStatsUnitSetValue(hUnit, i, 0);
	}
	nCount = nCount * 4 + 5;
	if (ArenaTestNoActChange(ptGame))
	{
		D2CommonStatsUnitSetValue(hUnit, 6, D2CommonStatsUnitCalcMaxHp(hUnit));
		D2CommonStatsUnitSetValue(hUnit, 8, D2CommonStatsUnitCalcMaxMana(hUnit));
	}
	D2CommonStatsUnitSetValue(hUnit, 10, D2CommonStatsUnitCalcMaxStamina(hUnit));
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
	const BYTE *pbLevel;

	*pnRead = 0;
	if (*(const WORD *)pbData != 26217)
		return 5;
	nClass = (int)ClientGetClass(ptClient);
	pbLevel = pbData + 2;
	i = 0;
	for (nSkill = sganSkillFirst[nClass]; nSkill < sganSkillFirst[nClass] + sganSkillCount[nClass]; nSkill++)
	{
		bLevel = pbLevel[i++];
		if (bLevel)
			SkillsSetLevel(hUnit, nSkill, bLevel, 1);
	}
	SCmdSendSkillList(ptClient, hUnit);
	nRead = sganSkillCount[nClass] + 2;
	SkillsRefreshUnit(hUnit);
	*pnRead = nRead;
	return 0;
}

int __fastcall PlrSaveUnpackItem(ITEMSAVE *ptItemSave, BYTE *pbBuffer)
{
	BITBUFFER tBuffer;
	DWORD i;
	int nOldId;
	GAMEITEMSTXT *ptStats;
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
	if (nOldId >= 0)
	{
		ptItemSave->nId = D2CommonItemTblsGetItemIndex(nOldId);
		ptStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(ptItemSave->nId);
		if (ptStats)
		{
			ptItemSave->dwItemCode = ptStats->code;
			return ITEMSAVE_PACKED;
		}
	}
	ptItemSave->nId = (DWORD)-1;
	ptItemSave->dwItemCode = 0;
	return ITEMSAVE_PACKED;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached);
int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);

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
	for (dwItem = 0; dwItem < (DWORD)wCount; dwItem++)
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
	nLoc = D2CommonITEMSGetCategory(hItem);
	if (!nLoc)
		return FALSE;
	if (!D2CommonINVENTORYSetLocSlot(ptInventory, hItem, nLoc))
		return FALSE;
	nPage = 3;
	if (nLoc == 11 || nLoc == 12)
		nPage = 4;
	if (!D2CommonINVENTORYAddItem(ptInventory, hItem, nPage))
		return FALSE;
	D2CommonITEMSSetCategory(hItem, nLoc);
	hItem->dwFlags0 &= ~2;
	D2CommonUnitSetMode(hItem, 1);
	D2CommonITEMSDataSetPage(hItem, 255);
	D2CommonITEMSDataSetCmdFlags(hItem, 8, 1);
	hItem->dwFlags0 &= ~33554432;
	(void)D2CommonINVENTORYAddDeltaNode(ptInventory, hItem);
	D2CommonUnitSetChanged(hUnit, 1);
	QuestsItemAcquired(ptGame, hUnit, hItem);
	return TRUE;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;
	DWORD dwX, dwY;

	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
	if (!hItem)
		return 13;
	switch (hItem->dwMode)
	{
	case IMODE_STORED:
		D2CommonUnitSetMode(hItem, 4);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
		D2CommonUnitSetX(hItem, dwX);
		D2CommonUnitSetY(hItem, dwY);
#line 398
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, (int)D2CommonUnitGetX(hItem), (int)D2CommonUnitGetY(hItem), FALSE, FALSE, NULL))
			return 13;
		break;
	case IMODE_EQUIP:
		if (!PlrSaveEquipCorpseItem(ptGame, hUnit, hItem))
			return 13;
		break;
	case IMODE_SOCKETED:
	{
		int nResult;

		if (!*phParent)
			return 13;
		D2CommonUnitSetMode(hItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, (*phParent)->dwId, &nResult, FALSE, TRUE, FALSE))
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

int __fastcall PlrSaveLoadCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent);

int __fastcall PlrSaveReadItemBuffers(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	ITEMBRIEF tBrief;
	BYTE *pbStart;
	UNIT *hItem;
	UNIT *hParent;
	UNIT *hSocketed;
	int nCount, nUsed, nSockets, nResult, nOffset, i, j;

	pbStart = pbData;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	nCount = *(WORD *)pbData;
	pbData += 2;
	for (i = 0; i < nCount; i++)
	{
		nOffset = pbStart - pbData;
		D2CommonITEMSUnpackBrief(pbData, nSize + nOffset, TRUE, &tBrief);
		if (tBrief.dwClassId == -1)
			return 14;
		hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize + nOffset, TRUE, &tBrief, &nUsed, dwVersion);
		if (!hItem)
			return 14;
		pbData += nUsed;
		A2Q3Nothing(ptGame, hItem);
		if (fCorpse)
			nResult = PlrSaveLoadCorpseItem(ptGame, hUnit, hItem, NULL);
		else
			nResult = PlrSaveLoadItem(ptGame, hUnit, hItem, NULL);
		nSockets = tBrief.nSockets;
		hParent = nSockets ? hItem : NULL;
		if (nResult)
		{
			SUnitFree(ptGame, hItem);
			if (nSockets)
				hParent = NULL;
		}
		for (j = 0; j < nSockets; j++)
		{
			nOffset = pbStart - pbData;
			D2CommonITEMSUnpackBrief(pbData, nSize + nOffset, TRUE, &tBrief);
			hSocketed = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize + nOffset, TRUE, &tBrief, &nUsed, dwVersion);
			if (!hSocketed)
				return 14;
			pbData += nUsed;
			A2Q3Nothing(ptGame, hSocketed);
			if (hParent)
			{
				if (fCorpse)
					PlrSaveLoadCorpseItem(ptGame, hUnit, hSocketed, hParent);
				else
					PlrSaveLoadItem(ptGame, hUnit, hSocketed, hParent);
			}
		}
	}
	if (pnRead)
		*pnRead = pbData - pbStart;
	return 0;
}

int __fastcall PlrSaveLoadCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent)
{
	int nResult;

	switch (hItem->dwMode)
	{
	case IMODE_STORED:
		D2CommonUnitSetMode(hItem, 4);
#line 490
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, (int)D2CommonUnitGetX(hItem), (int)D2CommonUnitGetY(hItem), FALSE, FALSE, NULL))
			return 13;
		break;
	case IMODE_EQUIP:
		if (!PlrSaveEquipCorpseItem(ptGame, hUnit, hItem))
			return 13;
		break;
	case IMODE_SOCKETED:
		if (!hParent)
			return 13;
		D2CommonUnitSetMode(hItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, hParent->dwId, &nResult, FALSE, TRUE, FALSE))
			return 13;
		break;
	default:
		return 13;
	}
	return 0;
}

int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	int nResult;

	nResult = 1;
	if (dwVersion)
	{
		switch (dwVersion)
		{
		case 71:
			nResult = PlrSaveReadItemRecords(ptGame, hUnit, pbData, dwVersion, nSize, fCorpse, pnRead);
			break;
		case 72:
		case 73:
		case 80:
		case 81:
		case 82:
		case 83:
		case 84:
		case 85:
		case 86:
		case 87:
		case 88:
		case 89:
		case 90:
		case 91:
		case 92:
			nResult = PlrSaveReadItemBuffers(ptGame, hUnit, pbData, dwVersion, nSize, fCorpse, pnRead);
			break;
		default:
			return 1;
		}
	}
	return nResult;
}

extern int PlrSaveReadCorpse(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead); __inline int PlrSaveReadCorpse(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	CLIENT *ptClient;
	UNIT *hCorpse;
	int nItemsRead, nResult;

	*pnRead = 0;
	pbData += 12;
	nSize -= 12;
	hCorpse = SUnitCreate(UNIT_PLAYER, hUnit->dwClassId, 0, 0, ptGame, NULL, 1, 17, 0);
	if (!hCorpse)
		return 8;
	hCorpse->dwFlags0 &= ~4;
#line 3446
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	SUnitSetClient(hCorpse, ptClient);
	D2CommonUnitSetPlayerName(hCorpse, ClientGetName(ptClient));
	SUnitInitSeed(hCorpse, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
	D2CommonStatsUnitSetActiveStateBit(hCorpse, 7, 1);
	hCorpse->dwFlags0 &= ~16;
	D2CommonINVENTORYSetOwnerId(hCorpse->ptInventory, hUnit->dwId);
	nItemsRead = 0;
	nResult = PlrSaveReadItems(ptGame, hCorpse, pbData, dwVersion, nSize, TRUE, &nItemsRead);
	if (nResult)
		return nResult;
	nSize = nItemsRead + 12;
	D2CommonINVENTORYAppendTrackedNode(hUnit->ptInventory, hCorpse->dwId, 0, 1);
	SCmdSendAllCorpse(ptGame, hUnit->dwId, hCorpse->dwId, 1);
	*pnRead = nSize;
	return 0;
}

int __fastcall PlrSaveReadCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	DWORD dwCorpse;
	WORD wCount;
	int nRead, nLength, nResult;

	*pnRead = 0;
	if (dwVersion)
	{
		switch (dwVersion)
		{
		case 71:
		case 72:
		case 73:
		case 80:
		case 81:
		case 82:
		case 83:
		case 84:
		case 85:
		case 86:
		case 87:
		case 88:
		case 89:
		case 90:
		case 91:
		case 92:
			break;
		default:
			return 1;
		}
	}
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nSize -= 4;
	nRead = 4;
	for (dwCorpse = 0; dwCorpse < (DWORD)wCount; dwCorpse++)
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
DWORD __fastcall PlrSaveConvertMercExperience(WORD wHireId, DWORD dwExperience)
{
	HIRELINGTXT *ptMercStats;
	DWORD dwNew;
	int nLevel;

	nLevel = 1;
	while ((DWORD)(PlrSaveGetOldMercExpFactor(wHireId, nLevel + 1) * (nLevel + 2) * (nLevel + 1) * 3) <= dwExperience && nLevel + 1 < 99)
		nLevel++;
	ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(wHireId, nLevel);
	if (ptMercStats)
	{
		dwNew = (DWORD)D2CommonMonsterKillsLogCalcExperience(nLevel, ptMercStats->exp_lvl);
		if (dwNew > dwExperience)
			return dwNew;
	}
	return dwExperience;
}
static __inline int PlrSaveReadIntro(UNIT *hUnit, BYTE *pbData, int *pnRead)
{
	SAVEINTRO tIntro;
	int i;

	*pnRead = 0;
	memcpy(&tIntro, pbData, sizeof(tIntro));
	if (tIntro.wTag != 30465)
		return 11;
	for (i = 0; i < 3; i++)
	{
		PlrIntroSetMetBits(((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits0[i]);
		PlrIntroSetIntroducedBits(((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits1[i]);
	}
	*pnRead = sizeof(tIntro);
	return 0;
}

static __inline int PlrSaveReadHireling(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nMaxLength, int *pnRead)
{
	THIREABLESAVEEX *ptHire;
	HIRELINGTXT *ptMercStats;
	PETDATA tData;
	UNIT *hPet;
	BYTE *pbItems;
	DWORD dwDead;
	DWORD dwExperience;
	int nLevel, nNext, nMaxLevel, nPlayerLevel, nItemsRead, nResult;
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
		FogErrorManagerLog("Premature end of save data.");
		return 14;
	}
	if (!*pbData)
	{
		*pnRead = 1;
		return 0;
	}
	*pnRead = 0;
	if ((DWORD)nMaxLength < sizeof(THIREABLESAVEEX))
	{
		FogErrorManagerLog("Premature end of save data.");
		return 14;
	}
	ptHire = (THIREABLESAVEEX *)pbData;
	pbItems = pbData + sizeof(THIREABLESAVEEX);
	dwDead = ptHire->dwFlags & 65536;
	ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(ptHire->wHireId, 1);
	if (!ptMercStats)
	{
		FogErrorManagerLog("Unable to load merc.");
		return 14;
	}
	if (dwVersion <= 89)
		ptHire->dwExperience = PlrSaveConvertMercExperience(ptHire->wHireId, ptHire->dwExperience);
	ptHire->wName += ptMercStats->wNameFirst;
	if (ptHire->wName > ptMercStats->wNameLast)
		ptHire->wName = ptMercStats->wNameFirst;
	hPet = SUnitNpcRestoreHire(ptGame, hUnit, ptHire->wName, ptHire->dwSeed, ptHire->wHireId, ptMercStats->Class, dwDead);
	if (!hPet)
	{
		*pnRead = pbItems - pbData;
		return 0;
	}
	tData.dwSeed = ptHire->dwSeed;
	tData.dwHireId = ptHire->wName;
	tData.dwField08New = ptHire->wHireId;
	PlayerPetsSetData(hUnit, 7, hPet->dwId, &tData);
	nPlayerLevel = D2CommonStatsUnitGetValue(hUnit, 12);
	nMaxLevel = D2CommonDataTblsGetMaxLevel(0);
	nLevel = 1;
	dwExperience = ptHire->dwExperience;
	if ((DWORD)D2CommonStatsUnitGetValue(hPet, 13) < dwExperience)
		D2CommonStatsUnitSetValue(hPet, 13, dwExperience);
	SUnitMsgUnitStat(hPet, 13, dwExperience);
	while (1)
	{
		ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(ptHire->wHireId, nLevel);
#line 3800
		D2ASSERT(ptMercStats);
		nNext = nLevel + 1;
		if (nNext > nMaxLevel || dwExperience < (DWORD)D2CommonMonsterKillsLogCalcExperience(nNext, ptMercStats->exp_lvl))
			break;
		nLevel = nNext;
	}
	MonsterAIHirelingLevelUp(ptGame, hUnit, hPet, nLevel);
	if (!hPet->ptInventory)
		hPet->ptInventory = (void *)D2CommonINVENTORYCreate(hPet->dwMemPool, hPet->dwId, 1, hPet->dwClassId, 0);
	if (dwDead)
	{
		PlayerPetsRemoveUnit(ptGame, hUnit, hPet);
		hPet->dwFlags0 |= 65536;
		SUnitSetMode(ptGame, hPet, 12);
		MonsterRemoveEvents(ptGame, hPet);
	}
	nMaxLength -= pbItems - pbData;
	nResult = PlrSaveReadItems(ptGame, hPet, pbItems, dwVersion, nMaxLength, FALSE, &nItemsRead);
	if (nResult)
		return nResult;
	pbItems += nItemsRead;
	ITEMSModeCheckEquipment(ptGame, hPet, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hPet, FALSE);
	D2CommonStatsUnitSetValue(hPet, 6, D2CommonStatsUnitCalcMaxHp(hPet));
	MonsterAIHirelingSendStats(ptGame, hUnit, 1);
	*pnRead = pbItems - pbData;
	return 0;
}

__inline int __fastcall PlrSaveReadHotkeys(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	SAVEHOTKEY *ptKey;
	CLIENT *ptClient;
	DWORD *pdwSwap;
	DWORD dwLeft, dwRight;
	int nSkill, i;

	*pnRead = 0;
#line 3863
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	if (!ptClient)
		return 0;
	*pnRead = 8 * sizeof(SAVEHOTKEY);
	if (dwVersion <= 72)
		return 0;
	for (i = 8, ptKey = (SAVEHOTKEY *)pbData; i < 16; i++, ptKey++)
	{
		nSkill = ptKey->bSkill;
		if (nSkill >= 156 && nSkill < 217)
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
		D2CommonUnitSetPlayerSwapLeftSkill(hUnit, dwLeft, -1);
		D2CommonUnitSetPlayerSwapRightSkill(hUnit, dwRight, -1);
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
	int nGold;
	int nLevel;
	int nLevelExp;
	BYTE *pbCur;

	hUnit = NULL;
	*phUnit = NULL;
	if ((DWORD)nSize < sizeof(SAVEHEADER))
		return 9;
	nResult = PlrSaveReadHeader(ptGame, ptClient, pbData, &hUnit, &fNew, &dwVersion, &dwField1e, &dwUnused, &dwLeftSkillId, &dwRightSkillId, &nRead);
	if (nResult != 0)
		return nResult;
	if (fNew)
		return PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
	*phUnit = hUnit;
	nSize = nSize - nRead;
	pbCur = pbData + nRead;
	nResult = PlrSaveReadQuests(hUnit, pbCur, &nRead);
	if (nResult != 0)
		return nResult;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadWaypoints(hUnit, pbCur, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadIntro(hUnit, pbCur, &nRead);
	if (nResult != 0)
		return nResult;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadStats(ptGame, hUnit, pbCur, 16, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	nLife = D2CommonStatsUnitGetValue(hUnit, 6);
	nMana = D2CommonStatsUnitGetValue(hUnit, 8);
	nGold = D2CommonStatsUnitGetValue(hUnit, 14);
	if (nGold < 0 || nGold > (int)D2CommonUnitCalcGoldLimit(hUnit))
		UnitStatSet(hUnit, 14, 0);
	nGold = D2CommonStatsUnitGetValue(hUnit, 15);
	if (nGold < 0 || nGold > (int)D2CommonUnitCalcGoldBankLimit(hUnit))
		UnitStatSet(hUnit, 15, 0);
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadSkills(ptGame, ptClient, hUnit, pbCur, dwUnused, dwVersion, &nRead);
	if (nResult != 0)
		return nResult;
	ArenaUnitAlwaysFalse(ptGame, hUnit);
	if (dwLeftSkillId)
		SkillsSetCurrent(hUnit, TRUE, (int)dwLeftSkillId, -1);
	if (dwRightSkillId)
		SkillsSetCurrent(hUnit, FALSE, (int)dwRightSkillId, -1);
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = dwLeftSkillId;
	ptPlrInfo->dwRightSkillId = dwRightSkillId;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadItems(ptGame, hUnit, pbCur, dwVersion, nSize, FALSE, &nRead);
	if (nResult != 0)
		goto lbDone;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadCorpses(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
	if (nResult != 0)
		goto lbDone;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nResult = PlrSaveReadHireling(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
	if (nResult != 0)
		goto lbDone;
	nSize = nSize - nRead;
	pbCur = pbCur + nRead;
	nRead = 0;
	PlrSaveReadHotkeys(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
lbDone:
	D2CommonStatsUnitSetValue(hUnit, 6, nLife);
	D2CommonStatsUnitSetValue(hUnit, 8, nMana);
	D2CommonStatsUnitSetValue(hUnit, 68, 100);
	D2CommonStatsUnitSetValue(hUnit, 67, 100);
	D2CommonStatsUnitSetValue(hUnit, 69, 100);
	nLevel = D2CommonStatsUnitGetBaseValue(hUnit, 12);
	nLevelExp = D2CommonDataTblsGetExperience(hUnit->dwClassId, nLevel);
	D2CommonStatsUnitSetValue(hUnit, 30, nLevelExp);
	if (ClientsGetWeaponSwitch(ptClient))
		SCmdSendWeaponSwitch(ptClient);
	return 0;
}

int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	BYTE bAct;

	ClientMarkNew(ptClient);
	DWORD dwClass = ClientGetClass(ptClient);
	hUnit = SUnitCreate(UNIT_PLAYER, (int)dwClass, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
	bAct = ClientGetAct(ptClient);
	PlrEvalInit(ptGame, hUnit, bAct);
	PlayerAddStartItems(hUnit, ptGame, bAct);
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = 0;
	ptPlrInfo->dwRightSkillId = 0;
	if (!bAct)
	{
		switch (hUnit->dwClassId)
		{
		case 1:
			SkillsSetCurrent(hUnit, FALSE, SKILL_SORCERESS_START, -1);
			ptPlrInfo->dwRightSkillId = 36;
			break;
		case 2:
			SkillsSetCurrent(hUnit, FALSE, SKILL_RAISESKELETON, -1);
			ptPlrInfo->dwRightSkillId = 70;
			break;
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

int __fastcall PlrSaveReadAnyCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	SAVEVERSIONHEAD tHead;

	if ((DWORD)nSize < sizeof(tHead))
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
	FogSafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2s", szPath, pszName);
	pFile = fopen(szFile, "rb");
	if (pFile)
	{
		dwRead = fread(abBuffer, 1, SAVE_BUFFER_SIZE, pFile);
		fclose(pFile);
		if (dwRead)
		{
			nResult = PlrSaveReadAnyCharacter(ptGame, ptClient, abBuffer, (int)dwRead, &hUnit, dwArg2, dwArg3, dwArg4);
			if (nResult != 0)
				return nResult;
		}
	}
	*phUnit = hUnit;
	if (hUnit == NULL)
		nResult = 14;
	return nResult;
}

static void PlrSaveTemplateCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit)
{
	CHARTEMPLATETXT *ptTemplate;
	UNIT *hUnit;
	DWORD dwExperience, dwExperiencePrev;
	int nTemplate, i;

	nTemplate = ClientGetCharTemplate(ptClient);
	ptTemplate = (CHARTEMPLATETXT *)D2CommonArenaGetCharTemplate(nTemplate, ArenaGetType(ptGame));
	hUnit = SUnitCreate(UNIT_PLAYER, ptTemplate->nClassId, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
	PlrEvalInit(ptGame, hUnit, 0);
	D2CommonStatsUnitSetValue(hUnit, 0, ptTemplate->str);
	D2CommonStatsUnitSetValue(hUnit, 1, ptTemplate->Int);
	D2CommonStatsUnitSetValue(hUnit, 2, ptTemplate->dex);
	D2CommonStatsUnitSetValue(hUnit, 3, ptTemplate->vit);
	dwExperience = D2CommonDataTblsGetExperience(ptTemplate->nClassId, ptTemplate->level);
	dwExperiencePrev = D2CommonDataTblsGetExperience(ptTemplate->nClassId, ptTemplate->level - 1);
	D2CommonStatsUnitSetValue(hUnit, 30, dwExperience);
	D2CommonStatsUnitSetValue(hUnit, 13, dwExperiencePrev);
	D2CommonStatsUnitSetValue(hUnit, 12, ptTemplate->level);
	D2CommonStatsUnitSetValue(hUnit, 9, ptTemplate->Mana << 8);
	D2CommonStatsUnitSetValue(hUnit, 8, ptTemplate->Mana << 8);
	D2CommonStatsUnitSetValue(hUnit, 7, ptTemplate->Hitpoints << 8);
	D2CommonStatsUnitSetValue(hUnit, 6, ptTemplate->Hitpoints << 8);
	D2CommonStatsUnitSetValue(hUnit, 27, ptTemplate->ManaRegenBonus);
	D2CommonStatsUnitSetValue(hUnit, 67, ptTemplate->Velocity);
	D2CommonStatsUnitSetValue(hUnit, 68, ptTemplate->AttackRate);
	D2CommonStatsUnitSetValue(hUnit, 69, ptTemplate->OtherRate);
	for (i = 0; i < 9; i++)
	{
		if (ptTemplate->Skill[i] && ptTemplate->SkillLevel[i])
			PlrSaveAddSkill(ptGame, ptClient, hUnit, ptTemplate->Skill[i], (BYTE)ptTemplate->SkillLevel[i]);
	}
	if (ptTemplate->RightSkill)
		SkillsSetCurrent(hUnit, FALSE, ptTemplate->Skill[ptTemplate->RightSkill - 1], -1);
	for (i = 0; i < 15; i++)
		PlayerAddStartItem(ptGame, hUnit, &ptTemplate->tItem[i]);
	QuestsPlayerStarted(ptGame, hUnit, TRUE);
	*phUnit = hUnit;
}

static BOOL PlrSaveIsClientGame(GAME *ptGame)
{
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		return TRUE;
	return FALSE;
}

static int PlrSaveReadFromClient(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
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

extern int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
__inline int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	UNIT *hUnit;
	int nResult;

	hUnit = NULL;
	nResult = PlrSaveLoadFile(ptGame, ptClient, szName, &hUnit, dwArg2, dwArg3, dwArg4);
	if (hUnit)
		QuestsPlayerStarted(ptGame, hUnit, FALSE);
	*phUnit = hUnit;
	return nResult;
}

int __fastcall PlrSaveLoadCharacter(GAME *ptGame, CLIENT *ptClient, char *szName, DWORD dwArg, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	int nResult;

	nResult = 0;
	if (ArenaTestCharTemplate(ptGame))
	{
		PlrSaveTemplateCharacter(ptGame, ptClient, phUnit);
	}
	else
	{
		if (PlrSaveIsClientGame(ptGame) || ptEventCallbackTable)
		{
			nResult = PlrSaveReadFromClient(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
			if (nResult)
				return nResult;
		}
		else
		{
			if (dwArg)
				nResult = PlrSaveReadFromDisk(ptGame, ptClient, szName, phUnit, dwArg2, dwArg3, dwArg4);
			else
				nResult = PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
			if (nResult)
				return nResult;
		}
#line 4710
		D2ASSERT(*phUnit);
	}
	SkillsRefreshUnit(*phUnit);
	return nResult;
}
