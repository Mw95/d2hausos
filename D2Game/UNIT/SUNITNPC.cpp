#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\UNIT\\SUNITNPC.CPP"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrMsg.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q3.h"
#include "SUnit.h"
#include "sunitproxy.h"
#include "SUNITNPC.h"
#include "../SKILLS/Skills.h"
#include "FogImports.h"
#include "UnitStat.h"
typedef int SUNITNPCPAD01; typedef int SUNITNPCPAD02; typedef int SUNITNPCPAD03; typedef int SUNITNPCPAD04; typedef int SUNITNPCPAD05; typedef int SUNITNPCPAD06; typedef int SUNITNPCPAD07; typedef int SUNITNPCPAD08; typedef int SUNITNPCPAD09; typedef int SUNITNPCPAD10; typedef int SUNITNPCPAD11; typedef int SUNITNPCPAD12; typedef int SUNITNPCPAD13; typedef int SUNITNPCPAD14; typedef int SUNITNPCPAD15; typedef int SUNITNPCPAD16; typedef int SUNITNPCPAD17; typedef int SUNITNPCPAD18; typedef int SUNITNPCPAD19; typedef int SUNITNPCPAD20;
#define UNIT_MONSTER			1
#define UNIT_ITEM				4

#define STAT_LIFE				6
#define STAT_MANA				8
#define STAT_STAMINA			10
#define STAT_LEVEL				12
#define STAT_GOLD				14
#define STAT_GOLDBANK			15
#define STAT_QUANTITY			70
#define STAT_DURABILITY			72

#define NPC_STATES				138
#define NPC_MAXFAILED			32
#define NPC_GAMBLEITEMS			12
#define NPC_GAMBLETRIES			100

#define SCMD_NPCRESULT			42
#define SCMD_UNITEVENT			44
#define SCMD_HIRE				78
#define SCMD_HIRELIST			79
#define SCMD_HIREGIVEN			80
#define SCMD_NPCREWARD			88

#define NPCRESULT_BOUGHT		0
#define NPCRESULT_SOLD			1
#define NPCRESULT_REPAIRED		2
#define NPCRESULT_REPAIREDALL	3
#define NPCRESULT_HIRED			5
#define NPCRESULT_HEALED		6
#define NPCRESULT_NOITEM		7
#define NPCRESULT_REFUSED		9
#define NPCRESULT_NOROOM		10
#define NPCRESULT_NOSALE		11
#define NPCRESULT_NOGOLD		12
#define NPCRESULT_NOHEAL		14
#define NPCRESULT_NOHIRE		15

#define NPCCLASS_HIRE1			150
#define NPCCLASS_HIRE2			198
#define NPCCLASS_HIRE3			252
#define HIRECLASS_1				271
#define HIRECLASS_2				338
#define HIRECLASS_3				359
#define HIREID_1_FIRST			3411
#define HIREID_1_LAST			3451
#define HIREID_2_FIRST			1019
#define HIREID_2_LAST			1039
#define HIREID_3_FIRST			1040
#define HIREID_3_LAST			1059
#define HIRE_OFFERS				10
#define HIRE_OFFERROWS			20

#define ITEMTYPE_7				7
#define ITEMTYPE_12				18
#define ITEMTYPE_16				22

#pragma pack(push, 1)
struct NPCEVENTPACKET
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwUnitId;
 	WORD		wEvent;
};
struct NPCHIREPACKET
{
 	BYTE		bCmd;
 	WORD		wId;
 	DWORD		dwSeed;
};
struct NPCHIREGIVENPACKET
{
 	BYTE		bCmd;
 	WORD		wKind;
 	WORD		wId;
 	BYTE		unobserved_05[10];
};
struct NPCREWARDPACKET
{
 	BYTE		bCmd;
 	DWORD		dwNpcId;
 	BYTE		bResult;
 	BYTE		unobserved_06;
};
#pragma pack(pop)
typedef struct NPCEVENTPACKET NPCEVENTPACKET;
typedef struct NPCHIREPACKET NPCHIREPACKET;
typedef struct NPCHIREGIVENPACKET NPCHIREGIVENPACKET;
typedef struct NPCREWARDPACKET NPCREWARDPACKET;

struct NPCGAMBLELIST
{
 	int			nCount;
 	DWORD		*pdwRows;
 	int			anLevelCount[100];
};
typedef struct NPCGAMBLELIST NPCGAMBLELIST;

static DWORD sgdwItemRin = 0;
static DWORD sgdwItemDgr = 0;
DWORD gdwNpcHealerId;

#define NPCSENDRESULT(hPlayer, bResult, dwId, bField01) \
	SCmdSendNpcResult(SUnitGetClient(hPlayer), SCMD_NPCRESULT, (bResult), \
		(DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD), (dwId), (bField01)); \

#define NPC_ACTS				4

void __fastcall SUnitNpcSendUnitEvent(UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hOther;
	NPCEVENTPACKET tPacket;

	hOther = hUnit->field_90;
	if (hOther && ClientGetPlayerUnit(ptClient, FALSE) != hOther)
		return;
	tPacket.bCmd = SCMD_UNITEVENT;
	tPacket.dwUnitId = hUnit->dwId;
	tPacket.bType = (BYTE)hUnit->eType;
	tPacket.wEvent = hUnit->wEvent;
	SCmdSendUnitSound(ptClient, (const struct SCMDCOPY8 *)&tPacket);
}

void __fastcall SUnitNpcTakeGamble(UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, GAME *ptGame, BOOL fToNpc)
{
	void *hInventory;
	int nResult;

	if (hItem == NULL || hNpc == NULL)
	{
		return;
	}
	hInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
	if (hInventory != NULL)
	{
		ITEMSModeTakeToCursor(ptGame, hNpc, hItem->dwId, &nResult, 0, FALSE, hInventory, FALSE);
		if (fToNpc != FALSE)
		{
			hItem->dwFlags |= 16;
			D2CommonUnitSetChanged(hNpc, 1);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
			D2CommonITEMSDataSetCmdFlags(hItem, 1, 1);
		}
		else
		{
			ITEMSFree(ptGame, hItem);
		}
		return;
	}
#line 329
	FogErrorManagerLog("Error at line %d of file %s", __LINE__, D2_THIS_FILE);
}

void __fastcall SUnitNpcReleaseItem(UNIT *hNPC  , UNIT *hItem , GAME *ptGame  , BOOL fToNpc)
{
	int nResult;

#line 338
	D2ASSERT(ptGame);
#line 339
	D2ASSERT(hNPC);
#line 340
	D2ASSERT(hItem);
	SUnitProxyBuyItem(ptGame, hNPC, hItem);
	if (!ITEMSIsInInventory(hNPC, hItem, NULL))
		return;
	ITEMSModeTakeToCursor(ptGame, hNPC, hItem->dwId, &nResult, 0, FALSE, NULL, FALSE);
	if (fToNpc)
	{
		hItem->dwFlags |= 16;
		D2CommonUnitSetChanged(hNPC, 1);
		(void)D2CommonINVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
		D2CommonITEMSDataSetCmdFlags(hItem, 1, 1);
		return;
	}
	ITEMSFree(ptGame, hItem);
}

static __inline void SUnitNpcSendHireI(CLIENT *ptClient, WORD wId, DWORD dwSeed)
{
	NPCHIREPACKET tPacket;

	tPacket.wId = wId;
	tPacket.dwSeed = dwSeed;
	tPacket.bCmd = SCMD_HIRE;
	SCmdSendHire(ptClient, (const struct SCMDCOPY7 *)&tPacket);
}

void __fastcall SUnitNpcSendHires(GAME *ptGame, CLIENT *ptClient, UNIT *hNpc, BOOL bFirst)
{
	NPCPROXY *pInv;
	DWORD *pdwHire;
	DWORD dwClassId;
	int nIndex;
	int i;

	(void)ptGame;
	(void)bFirst;
	if (hNpc->dwClassId != NPCCLASS_HIRE1 && hNpc->dwClassId != NPCCLASS_HIRE2 && hNpc->dwClassId != NPCCLASS_HIRE3)
		return;
	SCmdSendCmd(ptClient, SCMD_HIRELIST);
	pInv = SUnitProxyFindNpcOf(ClientGetGame(ptClient), hNpc, &nIndex);
	if (!pInv)
		return;
	dwClassId = hNpc->dwClassId;
	if (!pInv->ItemList.bHiresDrawn)
		SUnitNpcInitHires(ClientGetGame(ptClient), dwClassId, pInv);
	pdwHire = &pInv->ptHires->dwHired;
	for (i = NPCHIRE_COUNT; i; i--, pdwHire += 4)
	{
		if (pdwHire[1] && !pdwHire[0])
		{
			SUnitNpcSendHireI(ptClient, *(WORD *)(pdwHire - 2), pdwHire[-1]);
		}
	}
}

void __fastcall SUnitNpcInitHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	D2SEED *ptSeed;
	int nFirst;
	int nLast;
	int nId;
	int nOffer;
	int nStart;
	int i;

	if (pInv->ItemList.bHiresDrawn)
		return;
	pInv->ItemList.bHiresDrawn = 1;
	if (pInv->ptHires)
		return;
#line 57
	ptHires = (MONPETDESC *)D2ALLOCPOOL(ptGame->pMemPool, NPCHIRE_COUNT * sizeof(MONPETDESC));
	pInv->ptHires = ptHires;
	for (i = 0; i < (int)(NPCHIRE_COUNT * sizeof(MONPETDESC) / sizeof(DWORD)); i++)
		((DWORD *)ptHires)[i] = 0;
	ptSeed = SUnitProxyGetSeed(ptGame);
	ptHires = pInv->ptHires;
	if (dwClassId == NPCCLASS_HIRE2)
	{
		nFirst = HIREID_2_FIRST;
		nLast = HIREID_2_LAST;
	}
	else if (dwClassId == NPCCLASS_HIRE3)
	{
		nFirst = HIREID_3_FIRST;
		nLast = HIREID_3_LAST;
	}
	else
	{
		nFirst = HIREID_1_FIRST;
		nLast = HIREID_1_LAST;
	}
	for (nId = nFirst; nId <= nLast; nId++)
	{
		i = nId - nFirst;
		if (i >= NPCHIRE_COUNT)
			break;
		ptHires[i].wHireId = (WORD)(i + nFirst);
		ptHires[i].dwSeed = D2CommonSeedNext(ptSeed);
		ptHires[i].dwHired = 0;
		ptHires[i].dwOffered = 0;
	}
	for (nOffer = 0; nOffer < HIRE_OFFERS; nOffer++)
	{
		if (dwClassId == NPCCLASS_HIRE3 || dwClassId == NPCCLASS_HIRE2)
			i = (int)D2CommonSeedRand(ptSeed, HIRE_OFFERROWS);
		else
			i = (int)D2CommonSeedRand(ptSeed, NPCHIRE_COUNT);
		nStart = i;
		for (;;)
		{
			if (!ptHires[i].dwOffered && !ptHires[i].dwHired)
			{
				ptHires[i].dwOffered = 1;
				break;
			}
			i++;
			if (i >= NPCHIRE_COUNT)
				i = 0;
			if (i == nStart)
				return;
		}
	}
}

static __inline int SUnitNpcStockLevelI(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc)
{
	NPCPROXY *pInv;
	int nPlrLevel;
	int nLevel;
	int nIndex;

	nPlrLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL);
	if (!ptGame->bDifficultyLevel)
	{
		pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
		if (pInv)
		{
			int anLevelCap[NPC_ACTS] = { 12, 20, 28, 36 };

			if (pInv->ItemList.bAct < NPC_ACTS)
			{
				if (anLevelCap[pInv->ItemList.bAct] < nPlrLevel)
					nLevel = anLevelCap[pInv->ItemList.bAct];
				else
					nLevel = nPlrLevel;
			}
			else
				nLevel = nPlrLevel;
		}
		else
			nLevel = nPlrLevel;
	}
	else
		nLevel = nPlrLevel;
	return nLevel;
}

void __fastcall SUnitNpcFillStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, NPCSTATE *pList)
{
	NPCPROXY *pNPCNode;
	NPCPROXY *pInv;
	D2SEED *ptSeed;
	int nLevel;
	int nPlrLevel;
	int nFailed;
	int nIndex;
	int i;
	DWORD dwCount;
	DWORD j;
	DWORD dwRoll;
	int nQuality;
	DWORD dwClassId;
	BOOL fMagic;
	UNIT *hItem;
	ITEMSTXT *ptItemsTxt;

	ptSeed = SUnitProxyGetSeed(ptGame);
	pList->dwTick = GetTickCount();
	nFailed = 0;
	pNPCNode = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pNPCNode)
	{
		nLevel = SUnitNpcStockLevelI(ptGame, hPlayer, hNpc);
		for (i = 0; i < pNPCNode->ItemList.nItemStats; i++)
		{
			dwCount = D2CommonSeedBetween(ptSeed, pNPCNode->ItemList.pItemStats[i].Min, pNPCNode->ItemList.pItemStats[i].Max + 1);
			for (j = 0; j < dwCount; j++)
			{
				nQuality = 2;
				dwClassId = pNPCNode->ItemList.pItemStats[i].dwClassId;
				fMagic = FALSE;
				if (D2CommonITEMSTestTypeBitfieldFirstBit(dwClassId) == 1)
					fMagic = TRUE;
				dwRoll = D2CommonSeedRand(ptSeed, 100);
				if (nLevel < 5)
				{
					if (dwRoll > 90)
						nQuality = 1;
				}
				else if (nLevel < 10)
				{
					if (dwRoll > 85)
						nQuality = 3;
				}
				else if (dwRoll >= 75)
					nQuality = 3;
				if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pItemStats[i].dwClassId, ptGame, TRUE, nQuality, nLevel))
					nFailed++;
				if (nFailed > NPC_MAXFAILED)
					return;
			}
			if (D2CommonITEMSTestTypeBitfieldFirstBit(pList->pItemStats[i].dwClassId) == 1 && pList->pItemStats[i].MagicLvl <= nLevel)
			{
				NPCITEMSTAT *ptStat = &pNPCNode->ItemList.pItemStats[i];

				dwCount = D2CommonSeedBetween(ptSeed, ptStat->MagicMin, ptStat->MagicMax + 1);
				for (; dwCount > 0; dwCount--)
				{
					if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pItemStats[i].dwClassId, ptGame, TRUE, 4, nLevel))
						nFailed++;
				}
			}
		}
		for (i = 0; i < pNPCNode->ItemList.nPermItems; i++)
		{
			hItem = SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pnPermItems[i], ptGame, TRUE, 2, nLevel);
			if (hItem)
			{
				ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsGetItemStats(pList->pnPermItems[i]);
				if (ptItemsTxt->code == ' vqc' || ptItemsTxt->code == ' vqa')
					D2CommonStatsUnitSetValue(hItem, 70, D2CommonITEMSGetTypeMaxStack(hItem));
			}
			else
				nFailed++;
			if (nFailed > NPC_MAXFAILED)
				return;
		}
		return;
	}
#line 608
	D2ASSERT(pNPCNode != NULL);
}

void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner);

#line 611
UNIT *__fastcall SUnitNpcCreateStockItem(UNIT *hNPC  , DWORD dwRow, GAME *ptGame  , BOOL fAdd, int nQuality, int nLevel)
{
	ITEMSTXT *ptItemsTxt;
	const char *pszName;
	UNIT *hItem;
	BOOL fOk;
	BYTE bKind;
	int nDurability;
	int i;
	int j;

#line 209
	D2ASSERT(ptGame);
#line 210
	D2ASSERT(hNPC);
	if (ptGame->bDifficultyLevel > 0)
	{
		ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsGetItemStats(dwRow);
		if (ptGame->bDifficultyLevel == 1)
		{
			if (ptItemsTxt->NightmareUpgrade != 544766072)
				D2CommonItemTblsFindItemByCode(ptItemsTxt->NightmareUpgrade, &dwRow);
		}
		else if (ptItemsTxt->HellUpgrade != 544766072)
			D2CommonItemTblsFindItemByCode(ptItemsTxt->HellUpgrade, &dwRow);
	}
	hItem = NULL;
	for (i = 0; i < 2; i++)
	{
		for (j = 0; ; )
		{
			fOk = TRUE;
			hItem = ITEMSCreate(hNPC, dwRow, ptGame, 4, nQuality, 0, nLevel, FALSE, 0, 0);
			if (D2CommonITEMSDataGetModType(hItem) == 1 && !_stricmp(pszName = (const char *)D2CommonItemTblsGetLowQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem)), "Cracked"))
			{
				ITEMSFree(ptGame, hItem);
				hItem = NULL;
				fOk = FALSE;
			}
			j++;
			if (fOk)
				break;
			if (j >= 5)
				return NULL;
		}
		if (dwRow != hItem->dwClassId)
		{
			ITEMSFree(ptGame, hItem);
			nQuality = 2;
			hItem = NULL;
		}
		else
			i = 2;
	}
	if (hItem)
	{
		bKind = SUnitProxyGetItemKind(hItem);
		if (bKind == 255)
		{
			ITEMSFree(ptGame, hItem);
			return NULL;
		}
		((void (__stdcall *)(UNIT *, BYTE))D2CommonITEMSDataSetPageRaw)(hItem, bKind);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
#line 289
		D2CommonINVENTORYCheckDebug(hNPC->ptInventory);
#line 264

		if (!ITEMSModePlaceCursorItem(ptGame, hNPC, hItem->dwId, (int)D2CommonUnitGetX(hItem), ((int)D2CommonUnitGetY(hItem)), TRUE, TRUE, NULL))
		{
			SUnitProxyGiveItem(hNPC, ptGame, hItem, 0);
			return NULL;
		}
		SUnitProxySellItem(ptGame, hNPC, hItem, 0);
		D2CommonITEMSDataSetFlags(hItem, 16, 1);
		if (fAdd)
		{
			hItem->dwFlags |= 4;
			if (ITEMSModeHasContents(hItem))
				D2CommonITEMSDataSetFlags(hItem, 1, 1);
			D2CommonUnitSetChanged(hNPC, 1);
			(void)D2CommonINVENTORYAddDeltaNode(hNPC->ptInventory, hItem); }
	}
	return hItem;
}

static __inline BOOL SUnitNpcIsPermItem(GAME *ptGame, UNIT *hNpc, UNIT *hItem)
{
	NPCPROXY *pInv;
	ITEMSTXT *ptItemsTxt;
	DWORD dwClassId;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
		return FALSE;
	dwClassId = hItem->dwClassId;
	if (ptGame->bDifficultyLevel > 0)
	{
		ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsGetItemStats(dwClassId);
		if (ptItemsTxt->code == ' 4ph' || ptItemsTxt->code == ' 5ph')
			return TRUE;
	}
	for (i = 0; i < pInv->ItemList.nPermItems; i++)
	{
		if (dwClassId == pInv->ItemList.pnPermItems[i])
			return TRUE;
	}
	return FALSE;
}

void __fastcall SUnitNpcSell(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, WORD wItemMode, DWORD dwUnused4)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	UNIT *hCopy;
	NPCVISIT *ptVisit;
	void *ptSkill;
	BOOL fSellable;
	DWORD dwPrice;
	int nCharges;
	int nIndex;
	int nType;
	BYTE bKind;
	DWORD bDifficulty;
	CLIENT *ptClient;
	void *ptQuest;
	const char *pszLowQuality;
	NPCPROXY *ptProxy;

	(void)dwUnused4;
#line 980
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hNpc || hInteract != hNpc || !hItem)
		goto refused;
	if (!ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
		return;
	}
	if (hItem->dwMode != wItemMode || !D2CommonITEMSTestSellable(hItem))
		goto refused;
	bDifficulty = ptGame->bDifficultyLevel;
	ptQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[bDifficulty];
	dwPrice = D2CommonITEMSGetPrice(hItem, bDifficulty, ptQuest, hNpc->dwClassId, 1);
	fSellable = TRUE;
	if (D2CommonITEMSDataGetModType(hItem) == 1)
	{
		pszLowQuality = (const char *)D2CommonItemTblsGetLowQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
		if (!_stricmp(pszLowQuality, "Cracked"))
			fSellable = FALSE;
	}
#line 1039
	if (D2CommonITEMSDataTestFlags(hItem, 256))
#line 1002
		fSellable = FALSE;
#line 1043
	if (D2CommonITEMSGetType(hItem) == ITEMTYPE_7)
#line 1004
		fSellable = FALSE;
	if (ITEMSModeHasContents(hItem))
		fSellable = FALSE;
	ptProxy = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	ptVisit = SUnitProxyAddVisit(ptGame, ptProxy, hPlayer);
	if (ptVisit->bOwnStock)
		fSellable = FALSE;
	hCopy = NULL;
	if (fSellable && !SUnitNpcIsPermItem(ptGame, hNpc, hItem))
	{
		hCopy = SUnitNpcCopyItem(ptGame, hItem, hNpc);
		D2CommonUnitSetMode(hCopy, 4);
	}
	if (fSellable && hCopy)
	{
		bKind = SUnitProxyGetItemKind(hCopy);
		if (bKind == 255)
			ITEMSFree(ptGame, hCopy);
		else
		{
			D2CommonITEMSDataSetPage(hCopy, bKind);
#line 1082
			D2CommonINVENTORYCheckDebug(hNpc->ptInventory);
#line 1026
			if (!ITEMSModePlaceCursorItem(ptGame, hNpc, hCopy->dwId, (int)D2CommonUnitGetX(hCopy), (int)D2CommonUnitGetY(hCopy), TRUE, TRUE, NULL))
				ITEMSFree(ptGame, hCopy);
			else
			{
				SUnitProxySellItem(ptGame, hNpc, hCopy, 1);
				D2CommonITEMSDataSetFlags(hCopy, 16, 1);
				hCopy->dwFlags |= 4;
				if (ITEMSModeHasContents(hCopy))
					D2CommonITEMSDataSetFlags(hCopy, 1, 1);
				D2CommonUnitSetChanged(hNpc, 1);
				(void)D2CommonINVENTORYAddDeltaNode(hNpc->ptInventory, hCopy);
			}
		}
	}
	fSellable = TRUE;
	if (wItemMode == 0)
	{
		DWORD dwFlags;

#line 1108
		nType = (int)D2CommonITEMSGetType(hItem);
#line 1045
		if (nType == ITEMTYPE_16)
		{
			DWORD dwSkill;

			dwSkill = ((BOOKSTXT *)D2CommonItemTblsGetBook(D2CommonITEMSDataGetMagicSuffixAt(hItem, 0)))->skillscrolloffset;
			ptSkill = (void *)D2CommonSkillsFindByKey(hPlayer, dwSkill);
			if (ptSkill)
			{
				nCharges = (int)D2CommonSkillsGetNodeCount(ptSkill) - 1;
				if (nCharges <= 0)
				{
					if ((void *)D2CommonUnitGetRightSkill(hPlayer) == ptSkill)
						SkillsSetCurrent(hPlayer, FALSE, SKILL_ATTACK);
					nCharges = 0;
				}
				D2CommonSkillsSetNodeCount(ptSkill, nCharges);
				SCmdSendSkillState(SUnitGetClient(hPlayer), (BYTE)hPlayer->eType, hPlayer->dwId, (WORD)dwSkill, (BYTE)nCharges);
			}
		}
		else if (nType == ITEMTYPE_12)
		{
			int Count;
			DWORD dwSkill;

			Count = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
#line 1116
			D2ASSERT(Count >= 0);
			if (Count)
			{
				dwSkill = ((BOOKSTXT *)D2CommonItemTblsGetBook(D2CommonITEMSDataGetMagicSuffixAt(hItem, 0)))->skillbookoffset;
				ptSkill = (void *)D2CommonSkillsFindByKey(hPlayer, dwSkill);
				if (ptSkill)
				{
					nCharges = (int)D2CommonSkillsGetNodeCount(ptSkill) - Count;
					if (nCharges <= 0)
					{
						if ((void *)D2CommonUnitGetRightSkill(hPlayer) == ptSkill)
							SkillsSetCurrent(hPlayer, FALSE, SKILL_ATTACK);
						nCharges = 0;
					}
					D2CommonSkillsSetNodeCount(ptSkill, nCharges);
					SCmdSendSkillState(SUnitGetClient(hPlayer), (BYTE)hPlayer->eType, hPlayer->dwId, (WORD)dwSkill, (BYTE)nCharges);
				}
			}
		}
		ptClient = SUnitGetClient(hPlayer);
		dwFlags = 0;
		D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
		D2CommonITEMSDataSetPreviousPage(hItem, D2CommonITEMSDataGetPageRaw((DWORD)hItem));
		SCmdSendItemFromGrid(ptClient, hPlayer, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hPlayer, hItem, FALSE);
	}
	else if (wItemMode == 4)
	{
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
			fSellable = FALSE;
	}
	else
	{
		int nLoc;

		ITEMSModeUnequipToCursor(ptGame, hPlayer, D2CommonITEMSGetCategoryRaw((DWORD)hItem), TRUE, &nLoc);
	}
	if (!fSellable)
	{
refused:
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	ITEMSAddGold(ptGame, hPlayer, dwPrice);
	NPCSENDRESULT(hPlayer, NPCRESULT_SOLD, dwItemId, 3);
}

void __fastcall SUnitNpcRestoreHire(GAME *ptGame, UNIT *hPlayer, DWORD dwHire, DWORD dwSeed)
{
	MONPETDESC *ptHire;
	COLPOINT tCoord;
	GAMEROOM *hRoom;
	UNIT *hHire;
	DWORD dwNpcClass;
	int nHireClass;
	int nFirst;
	int nAct;
	int nIndex;
	MONPETDESC tDesc;
	NPCPROXY *ptProxy;

	nAct = D2CommonMonsterKillsLogClassify(0, dwHire);
	if (nAct < 0 || hPlayer->bAct != nAct)
		return;
	switch (nAct)
	{
	case 0:
		nHireClass = HIRECLASS_1;
		dwNpcClass = NPCCLASS_HIRE1;
		nFirst = HIREID_1_FIRST;
		break;
	case 1:
		nHireClass = HIRECLASS_2;
		dwNpcClass = NPCCLASS_HIRE2;
		nFirst = HIREID_2_FIRST;
		break;
	default:
		nHireClass = HIRECLASS_3;
		dwNpcClass = NPCCLASS_HIRE3;
		nFirst = HIREID_3_FIRST;
		break;
	}
	ptProxy = SUnitProxyFindNpc(ptGame, dwNpcClass, &nIndex);
	ptHire = ptProxy->ptHires;
	if (ptHire)
	{
		ptHire += (WORD)dwHire - nFirst;
		if (!ptHire->dwOffered)
			ptHire->dwHired = 1;
	}
	hHire = MonsterSpawnNear(ptGame, hPlayer, nHireClass, 1, 4, 0);
	if (!hHire)
	{
		tCoord.nX = (int)D2CommonUnitGetX(hPlayer);
		tCoord.nY = (int)D2CommonUnitGetY(hPlayer);
		D2CommonCollisnFindFreeArea(D2CommonUnitGetPathRoom(hPlayer), &tCoord, 1, 7169, &hRoom);
		if (hRoom)
		{
			hHire = MonsterSpawn(ptGame, hRoom, tCoord.nX, tCoord.nY, nHireClass, 1, -1, 0);
			if (!hHire)
				return;
		}
		tDesc.dwSeed = dwSeed;
		tDesc.wHireId = (WORD)dwHire;
		MonsterAIPetInit(ptGame, hPlayer, hHire, &tDesc);
		return;
	}
	tDesc.dwSeed = dwSeed;
	tDesc.wHireId = (WORD)dwHire;
	MonsterAIPetInit(ptGame, hPlayer, hHire, &tDesc);
}

UNIT *__fastcall SUnitNpcCopyItem(GAME *ptGame, UNIT *hItem, UNIT *hNpc)
{
	void *pInventory;
	ITEMCREATE tCreate;
	UNIT *hNewItem;
	UNIT *hNewItemItem;
	void *hNode;
	int nResult;
	UNIT *hKey;

	ITEMSFillCreate(ptGame, &tCreate, hItem, 1);
	hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 1457
	D2ASSERT(hNewItem);
	if (!ITEMSModeHasContents(hItem))
		return hNewItem;
	pInventory = hItem->ptInventory;
	for (hNode = D2CommonINVENTORYGetCategoryListHead(pInventory); hNode; hNode = (void *)D2CommonINVENTORYNodeGetNext(hNode))
	{
		hKey = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		ITEMSFillCreate(ptGame, &tCreate, hKey, 1);
		hNewItemItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 1467
		D2ASSERT(hNewItemItem);
		D2CommonUnitSetMode(hNewItemItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hNpc, hNewItemItem->dwId, hNewItem->dwId, &nResult, FALSE, TRUE, FALSE))
		{
#line 1472
			D2ASSERT(0);
		}
	}
	return hNewItem;
}

void __fastcall SUnitNpcBuy(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5)
{
	UNIT *hInteract;
	UNIT *hNpc;

#line 1749
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		SUnitNpcBuyItem(ptGame, hPlayer, hNpc, dwItemId, dwUnused3, dwItemMode, dwUnused5);
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

static __inline void *SUnitNpcQuestRecordI(GAME *ptGame, UNIT *hPlayer)
{
	return ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

static __inline BOOL SUnitNpcPayGoldI(UNIT *hPlayer, int nPrice)
{
	int nGold;

	nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
	if (D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK) + nGold < nPrice)
		return FALSE;
	if (nPrice <= nGold)
		UnitStatAdd(hPlayer, STAT_GOLD, -nPrice);
	else
	{
		UnitStatAdd(hPlayer, STAT_GOLD, -nGold);
		UnitStatAdd(hPlayer, STAT_GOLDBANK, nGold - nPrice);
	}
	return TRUE;
}

void __fastcall SUnitNpcBuyItem(GAME *ptGame  , UNIT *hPlayer, UNIT *hNpc, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5)
{
	UNIT *hItem;
	UNIT *hNew;
	UNIT *hTome;
	UNIT *hWeapon;
	void *hInventory;
	void *hOwnInventory;
	int nPrice;
	int nGold;
	int nGoldBank;
	int nGoldNow;
	DWORD dwClassId;
	DWORD dwWeaponType;
	int nResult;
	DWORD bDifficulty;
	void *pRecord;
	BYTE fEquip;
	PLRINFO *ptInfo;

	(void)dwUnused3;
	(void)dwUnused5;
#line 1490
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem != NULL)
	{
		dwItemMode = (WORD)dwItemMode;
		if (dwItemMode == 0)
		{
			if (!ITEMSIsInInventory(hNpc, hItem, NULL))
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return;
			}
		}
		else if (dwItemMode == 2)
		{
			hOwnInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
			if (hOwnInventory)
			{
				if (ITEMSIsInInventory(hNpc, hItem, hOwnInventory) != 1)
				{
					NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
					return;
				}
			}
			else
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return;
			}
		}
		bDifficulty = ptGame->bDifficultyLevel;
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[bDifficulty];
		nPrice = (int)D2CommonITEMSGetPrice(hItem, bDifficulty, pRecord, hNpc->dwClassId, dwItemMode);
		nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
		nGoldBank = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK);
		if (nPrice > nGold + nGoldBank)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		hInventory = hPlayer->ptInventory;
		if (D2CommonINVENTORYGetCursorItem(hInventory))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, (DWORD)-1, 0);
			return;
		}
		if (ITEMSModeFindTomeFor(ptGame, hPlayer, hItem, TRUE))
		{
			if (!SUnitNpcPayGoldI(hPlayer, nPrice))
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
				return;
			}
			hTome = ITEMSModeFindTomeFor(ptGame, hPlayer, hItem, FALSE);
			SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, dwItemMode);
			NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hTome->dwId, 5);
			return;
		}
		hNew = SUnitNpcCopyItem(ptGame, hItem, hNpc);
		if (hNew == NULL)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
		if (!SUnitNpcPayGoldI(hPlayer, nPrice))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		ptInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
		ptInfo->dwBoughtItemId = hNew->dwId;
		D2CommonUnitSetMode(hNew, 4);
		dwClassId = hNew->dwClassId;
		if (!D2CommonITEMSTestAutobeltOrFits(hInventory, hNew) || !ITEMSModePutInBelt(ptGame, hPlayer, hNew->dwId, 0, TRUE, &nResult))
		{
			fEquip = TRUE;
			hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
			dwWeaponType = D2CommonUnitGetItemFlagsWord(hPlayer);
			if (dwClassId == gdwItemCqv && hWeapon && dwWeaponType != 7)
				fEquip = FALSE;
			if (dwClassId == gdwItemAqv && hWeapon && dwWeaponType != 1)
				fEquip = FALSE;
			if (hWeapon && D2CommonITEMSIsWeapon(hNew))
				fEquip = FALSE;
			if (!hWeapon && (dwClassId == gdwItemCqv || dwClassId == gdwItemAqv))
				fEquip = FALSE;
			if (!fEquip || !ITEMSModeEquipFromGround(ptGame, hPlayer, hNew, FALSE))
			{
				D2CommonITEMSDataSetPage(hNew, 0);
#line 1697
				D2CommonINVENTORYCheckDebug(hPlayer->ptInventory);
#line 1580
				if (!ITEMSModePlaceCursorItem(ptGame, hPlayer, hNew->dwId, 0, 0, TRUE, TRUE, NULL))
				{
					if (nGold - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD))
						UnitStatAdd(hPlayer, STAT_GOLD, nGold - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD));
					if (nGoldBank - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK))
						UnitStatAdd(hPlayer, STAT_GOLDBANK, nGoldBank - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK));
					ITEMSFree(ptGame, hNew);
					NPCSENDRESULT(hPlayer, NPCRESULT_NOROOM, (DWORD)-1, 0);
					return;
				}
			}
		}
		SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, dwItemMode);
		D2CommonITEMSDataSetFlags(hNew, 2, 1);
		NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hNew->dwId, 4);
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
}

void __fastcall SUnitNpcReplaceStock(GAME *ptGame, UNIT *hNpc, UNIT *hItem, UNIT *hPlayer, DWORD dwItemMode )
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptOwn;
	void *hNode;
	UNIT *hFound;
	void *hNext;
	DWORD dwPlayerId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv->dwGambler && dwItemMode == 2)
	{
		ptOwn = pInv->ptPlayerInvs;
		dwPlayerId = hPlayer->dwId;
		for (; ptOwn; ptOwn = ptOwn->ptNext)
		{
			if (ptOwn->dwUnitId != dwPlayerId)
				continue;
			if (!ptOwn->ptInventory)
				break;
			for (hNode = D2CommonINVENTORYGetCategoryListHead(ptOwn->ptInventory); hNode; hNode = hNext)
			{
				hFound = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
				hNext = (void *)D2CommonINVENTORYNodeGetNext(hNode);
				if (hFound == hItem)
				{
					SUnitNpcTakeGamble(hPlayer, hNpc, hItem, ptGame, TRUE);
					return;
				}
			}
			break;
		}
	}
	if (!SUnitNpcIsPermItem(ptGame, hNpc, hItem))
		SUnitNpcReleaseItem(hNpc, hItem, ptGame, TRUE);
}

static void SUnitNpcHireOffer(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, WORD wHire)
{
	MONKILLSRECORD tRecord;
	NPCPROXY *pInv;
	MONPETDESC *ptHire;
	UNIT *hHire;
	DWORD dwHireClass;
	DWORD dwClassId;
	int nLevel;
	int nIndex;
	int nFirst;
	int nLast;
	int nPrice;
	int nGold;
	BOOL fFirst;
	void *pQuest;
	int nThreats;
	THREATNODE **pptThreats;

	nLevel = SUnitNpcStockLevelI(ptGame, hPlayer, hNpc);
	D2CommonUnitGetPlrInfo(hPlayer);
	if (hNpc->dwClassId == NPCCLASS_HIRE1 && nLevel < 8)
	{
		pQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pQuest, 2, 0))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
			return;
		}
	}
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
		goto refused;
	dwClassId = hNpc->dwClassId;
	if (dwClassId == NPCCLASS_HIRE2)
	{
		nFirst = HIREID_2_FIRST;
		nLast = HIREID_2_LAST;
		dwHireClass = HIRECLASS_2;
	}
	else if (dwClassId == NPCCLASS_HIRE3)
	{
		nFirst = HIREID_3_FIRST;
		nLast = HIREID_3_LAST;
		dwHireClass = HIRECLASS_3;
	}
	else
	{
		nFirst = HIREID_1_FIRST;
		nLast = HIREID_1_LAST;
		dwHireClass = HIRECLASS_1;
	}
	if ((int)wHire < nFirst || (int)wHire > nLast)
		goto refused;
	ptHire = &pInv->ptHires[wHire - nFirst];
	if (ptHire->wHireId != wHire || ptHire->dwHired)
		goto refused;
	tRecord.nKind = D2CommonMonsterKillsLogClassify(0, ptHire->wHireId);
	D2CommonMonsterKillsLogRollRecord(ptHire->dwSeed, &tRecord, ptGame->bDifficultyLevel);
	nPrice = tRecord.nCost;
	if (!SUnitNpcPayGoldI(hPlayer, nPrice))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	hHire = MonsterSpawnNear(ptGame, hNpc, dwHireClass, 1, 4, 0);
	if (!hHire)
	{
		hHire = MonsterSpawnNear(ptGame, hPlayer, dwHireClass, 1, 4, 0);
		if (!hHire)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOHIRE, (DWORD)-1, 0);
			return;
		}
	}
	ptHire->dwHired = 1;
	MonsterAIPetInit(ptGame, hPlayer, hHire, ptHire);

	pptThreats = ((MONSTERDATA *)hNpc->uTypeData)->pptThreats;
	nThreats = MonsterAICountThreats(pptThreats);
	SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer), hNpc, (nThreats <= 1));
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, hHire->dwId, 0);
	SUnitNpcRenewHires(ptGame, dwClassId, pInv);
	return;

refused:
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

void __fastcall SUnitNpcHire(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId, WORD wHire)
{
	UNIT *hInteract;
	UNIT *hNpc;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		SUnitNpcHireOffer(ptGame, hPlayer, hNpc, wHire);
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

void __fastcall SUnitNpcRenewHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHire;
	int nLeft;
	int i;

	nLeft = 0;
	ptHire = pInv->ptHires;
	for (i = NPCHIRE_COUNT; i; i--, ptHire++)
	{
		if (ptHire->dwOffered && !ptHire->dwHired)
			nLeft++;
	}
	if (nLeft)
		return;
#line 1223
	D2FREEPOOL(ptGame->pMemPool, pInv->ptHires);
	pInv->ptHires = NULL;
	pInv->ItemList.bHiresDrawn = 0;
	SUnitNpcInitHires(ptGame, dwClassId, pInv);
}

void __fastcall SUnitNpcRepairItem(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, WORD wItemMode, DWORD dwFlags)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	int nDurability;
	int nPrice;
	DWORD dwDifficulty;
	void *pQuest;
	int nMax;
	int nGold;
	DWORD dwPerPoint;
	int nPoints;
	int nNew;

#line 1791
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (hNpc->dwClassId != 257 && hNpc->dwClassId != 154 && hNpc->dwClassId != 178 && hNpc->dwClassId != 253)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (dwFlags & 0x80000000)
	{
		dwDifficulty = ptGame->bDifficultyLevel;
		pQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[dwDifficulty];
		nPrice = D2CommonITEMSGetAllRepairCosts(ptGame, hPlayer, hNpc->dwClassId, dwDifficulty, pQuest, NULL);
		if (!nPrice)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
		if (!SUnitNpcPayGoldI(hPlayer, nPrice))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		D2CommonITEMSGetAllRepairCosts(ptGame, hPlayer, hNpc->dwClassId, ptGame->bDifficultyLevel, SUnitNpcQuestRecordI(ptGame, hPlayer), SUnitNpcRestoreItem);
		NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
		return;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || !ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nMax = D2CommonStatsUnitCalcMaxDurability(hItem);
	if (!nMax)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nPrice = (int)D2CommonITEMSGetPrice(hItem, ptGame->bDifficultyLevel, SUnitNpcQuestRecordI(ptGame, hPlayer), hNpc->dwClassId, 3);
	nDurability = D2CommonStatsUnitGetValue(hItem, STAT_DURABILITY);
	if (nDurability >= nMax)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!SUnitNpcPayGoldI(hPlayer, nPrice))
	{
		nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
		dwPerPoint = ((DWORD)nPrice << 10) / (DWORD)(nMax - nDurability);
		if (nGold > 0 && (int)dwPerPoint < nGold << 10 && (int)dwPerPoint > 0)
		{
			nPoints = (nGold << 10) / (int)dwPerPoint;
#line 1908
			if (!D2CommonITEMSDataTestFlags(hItem, 256))
			{
				if (SUnitNpcPayGoldI(hPlayer, nGold))
				{
					nNew = nPoints + nDurability;
					if (nMax < nNew)
						nNew = nMax;
					D2CommonStatsUnitSetValue(hItem, STAT_DURABILITY, nNew);
					SCmdSendItemStat(SUnitGetClient(hPlayer), hItem, 1, STAT_DURABILITY, nNew);
					NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
					return;
				}
			}
		}
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	SUnitNpcRestoreItem(ptGame, hItem, hPlayer);
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
}

void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	int nDurability;

#line 153
	if (D2CommonITEMSDataTestFlags(hItem, 256))
	{
		ITEMSModeRepairItem(ptGame, hOwner, hItem);
		return;
	}
	nDurability = D2CommonStatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		D2CommonStatsUnitSetValue(hItem, STAT_DURABILITY, nDurability);
		if (hOwner)
			SCmdSendItemStat(SUnitGetClient(hOwner), hItem, 1, STAT_DURABILITY, nDurability);
	}
}

#line 1933
static void * SUnitNpcInventory(UNIT *h)
{
	return h->ptInventory;
}

void __fastcall SUnitNpcRepairAll(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	void *hNode;
	void *hNext;
	DWORD dwLoc;
	int nCost;
	int nGold;
	void *pRec;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
		goto refused;
	nCost = (int)D2CommonITEMSCountUnidentified(hPlayer);
	if (!nCost)
		goto refused;
	pRec = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (D2CommonStepTestGridBit(pRec, 4, 0) != 1)
	{
		pRec = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (D2CommonStepTestGridBit(pRec, 4, 1) != 1)
		{
			nCost *= 100;
			if (!SUnitNpcPayGoldI(hPlayer, nCost))
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
				return;
			}
		}
	}
	for (hNode = D2CommonINVENTORYGetCategoryListHead(hPlayer->ptInventory); hNode; hNode = hNext)
	{
		hNext = (void *)D2CommonINVENTORYNodeGetNext(hNode);
		dwLoc = D2CommonINVENTORYNodeGetCategory(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if ((dwLoc == 1 && (!D2CommonITEMSDataGetPage(hItem) || D2CommonITEMSDataGetPage(hItem) == 3)) || dwLoc == 3)
		{
#line 1988
			if (!D2CommonITEMSDataTestFlags(hItem, 16))
#line 1880
				ITEMSModeMarkHandItem(hPlayer, hItem);
		}
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIREDALL, (DWORD)-1, 0);
	return;

refused:
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

static void SUnitNpcRefuseReward(GAME *ptGame, UNIT *hPlayer, CLIENT *ptClient, NPCREWARDPACKET *ptPacket, DWORD dwItemId)
{
	ptPacket->bResult = 7;
	SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)ptPacket);
	ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
}

void __fastcall SUnitNpcInteract(GAME *ptGame, UNIT *hPlayer, DWORD dwAction, DWORD dwNpcId, DWORD dwItemId)
{
	ITEMCREATE tCreate;
	ITEMCREATE tCreateBack;
	COLPOINT tCoord;
	COLPOINT tSpawn;
	NPCREWARDPACKET tPacket;
	GAMEROOM *hRoom;
	CLIENT *ptClient;
	UNIT *hNpc;
	UNIT *hItem;
	UNIT *hReward;
	DWORD dwClassId;
	DWORD dwWaypoint;
	BOOL fFirst;
	int nLevel;
	void *pRecord;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || !hPlayer)
		return;
	dwClassId = hNpc->dwClassId;
	if (!((MONSTATSTXT *)D2CommonMonsterTblsGetStats(dwClassId))->bInteract)
		return;
	fFirst = FALSE;
	if (MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats) == 1)
		fFirst = TRUE;
	if (dwAction == 1)
	{
#line 2025
		D2CommonINVENTORYCheckDebug(hNpc->ptInventory);
#line 1925
		MonsterAIAckThreat(hNpc, hPlayer);
		SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, FALSE);
		return;
	}
	if (dwAction == 2)
	{
#line 2032
		D2CommonINVENTORYCheckDebug(hNpc->ptInventory);
#line 1932
		MonsterAIAckThreat(hNpc, hPlayer);
		SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, TRUE);
		return;
	}
	if (dwAction == 3)
	{

		SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer), hNpc, (MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats) <= 1));
		return;
	}
	if (dwClassId == 154)
	{
		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
		ptClient = SUnitGetClient(hPlayer);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 3, 1))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!D2CommonITEMSTestModifiable(hItem))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		ITEMSFillCreate(ptGame, &tCreate, hItem, 0);
		ITEMSFillCreate(ptGame, &tCreateBack, hItem, 1);
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		tCreate.dwQuality = 6;
		nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
		if (nLevel > 5)
			nLevel += 4;
		tCreate.nLevel = nLevel;
		hReward = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (!hReward)
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			hItem = ITEMSCreateFromRecord(ptGame, &tCreateBack, FALSE);
			D2CommonUnitSetMode(hItem, 4);
			ITEMSModeDropCursorItem(ptGame, hPlayer, hItem->dwId);
			return;
		}
		SUnitNpcRestoreItem(ptGame, hReward, NULL);
#line 1980
		D2CommonITEMSDataSetFlags(hReward, 16, 1);
		D2CommonITEMSDataSetPage(hReward, 0);
#line 2134
		D2CommonINVENTORYCheckDebug(hPlayer->ptInventory);
#line 1983
		if (!ITEMSModePlaceCursorItem(ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
		{
			D2CommonUnitSetMode(hReward, 3);
			D2CommonUnitGetPosition(hPlayer, &tCoord);
			hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hPlayer);
			hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
			if (hRoom)
			{
				D2CommonUnitInitPosition(0, hReward, hRoom, tSpawn.nX, tSpawn.nY);
				D2CommonUnitSetCollision(hReward, hRoom, tSpawn.nX, tSpawn.nY);
				D2CommonAddUnitToRoom(hReward, hRoom);
			}
			else
			{
				nLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
				UnitStatAdd(hPlayer, STAT_GOLD, nLevel);
			}
		}
		A1Q3Deactivate(ptGame, hPlayer);
		tPacket.bResult = 6;
		SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
		return;
	}
	if (dwClassId == 155)
	{
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 6, 0))
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 0);
		QuestsChangedLevel(ptGame, hPlayer, (QUESTLEVELMSG *)hNpc, 40, 1);
		if (D2CommonWaypointGetLevelIndex(LEVEL_ACT_2_TOWN, &dwWaypoint))
		{
			WORD *pwWaypoints = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];

			D2CommonWaypointSetField(pwWaypoints, dwWaypoint);
		}
		return;
	}
	if (dwClassId == 175)
	{
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_1_TOWN, 5);
		return;
	}
	if (dwClassId == 210)
	{
		if (dwAction)
			return;
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 14, 0))
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_3_TOWN, 0);
		QuestsChangedLevel(ptGame, hPlayer, (QUESTLEVELMSG *)hNpc, 75, 40);
		if (D2CommonWaypointGetLevelIndex(LEVEL_ACT_3_TOWN, &dwWaypoint))
		{
			WORD *pwWaypoints = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];

			D2CommonWaypointSetField(pwWaypoints, dwWaypoint);
		}
		return;
	}
	if (dwClassId == 264 && !dwAction)
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 5);
}

void __fastcall SUnitNpcOpenTrade(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC  , BOOL fFirst, BOOL fOwn)
{
	NPCPROXY *pInv;
	NPCPROXY *pNpc;
	NPCSTATE *ptState;
	NPCPLAYERINV *ptOwn;
	void *hNode;
	void *hNext;
	void *hInventory;
	UNIT *hItem;
	DWORD dwClassId;
	BOOL fFound;
	DWORD dwPlayerId;
	int nIndex;
	int nIndex2;

#line 644
	D2ASSERT(hNPC);
	pInv = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex);
	pInv->dwTradeOpened = 1;
	pInv->dwUnitId = hNPC->dwId;
	dwClassId = hNPC->dwClassId;
	pNpc = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex2);
	if (pNpc)
	{
		if (fOwn)
		{
			if (pNpc->dwGambler)
			{
				SUnitProxyAddVisit(ptGame, pNpc, hPlayer)->bOwnStock = 1;
				ptOwn = pNpc->ptPlayerInvs;
				dwPlayerId = hPlayer->dwId;
				fFound = FALSE;
				for (; ptOwn; ptOwn = ptOwn->ptNext)
				{
					if (ptOwn->dwUnitId == dwPlayerId)
						fFound = TRUE;
				}
				if (!fFound)
					SUnitNpcFillGamble(ptGame, hNPC, hPlayer, pNpc);
			}
		}
		else
		{
			ptState = &pNpc->ItemList;
			if (ptState && ptState->bVendor)
			{
				SUnitProxyAddVisit(ptGame, pNpc, hPlayer)->bOwnStock = 0;
				if (!ptState->bStockFilled)
				{
#line 2423
					D2CommonINVENTORYCheckDebug(hNPC->ptInventory);
#line 678
					SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
					ptState->bStockFilled = 1;
				}
				if (!ptState->bHiresDrawn)
				{
					if (dwClassId == NPCCLASS_HIRE1 || dwClassId == NPCCLASS_HIRE2 || dwClassId == NPCCLASS_HIRE3)
						SUnitNpcInitHires(ptGame, dwClassId, pNpc);
					ptState->bHiresDrawn = 1;
				}
			}
		}
	}
	if (hNPC->dwClassId == NPCCLASS_HIRE1 || hNPC->dwClassId == NPCCLASS_HIRE2)
		return;
	if (fFirst && !fOwn && pInv)
	{
		ptState = &pInv->ItemList;
		if (ptState->bRenewPending)
		{
			ptState->bRenewPending = 0;
			SUnitProxyResetNpc(ptGame, pInv, hNPC);
#line 669
			D2CommonINVENTORYCheckDebug(hNPC->ptInventory);
#line 700
			SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
			ptState->bStockFilled = 1;
		}
	}

	D2CommonUnitSetChanged(hNPC, 1);
	if (!fOwn)
	{
		for (hNode = D2CommonINVENTORYGetCategoryListHead(SUnitNpcInventory(hNPC)); hNode; hNode = hNext)
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
			hNext = (void *)D2CommonINVENTORYNodeGetNext(hNode);
			if (hItem)
			{
				hItem->dwFlags |= 4;
				if (ITEMSModeHasContents(hItem))
					D2CommonITEMSDataSetFlags(hItem, 1, 1);
				(void)D2CommonINVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
			}
		}
	}
	else
	{
		hInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNPC);
		if (hInventory)
		{
			for (hNode = D2CommonINVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
			{
				hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
				hNext = (void *)D2CommonINVENTORYNodeGetNext(hNode);
				if (hItem)
				{
					hItem->dwFlags |= 4;
					if (ITEMSModeHasContents(hItem))
						D2CommonITEMSDataSetFlags(hItem, 1, 1);
					(void)D2CommonINVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
				}
			}
		}
	}
}

void __fastcall SUnitNpcMarkBought(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;
	PLRINFO *pInfo;

	pInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (pInfo->dwBoughtItemId == dwItemId)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
#line 2281
		if (hItem && !D2CommonITEMSDataTestFlags(hItem, 16))
#line 762
			ITEMSModeMarkHandItem(hPlayer, hItem);
	}
}

void __fastcall SUnitNpcFillGamble(GAME *ptGame, UNIT *hNpc, UNIT *hPlayer, NPCPROXY *pInv )
{
	NPCGAMBLELIST *ptGamble;
	NPCPLAYERINV *ptOwn;
	D2SEED *ptSeed;
	UNIT *hItem;
	DWORD dwRow;
	int nItems;
	int nLevel;
	int nItemLevel;
	int nQuality;
	int nRoll;

	if (!sgdwItemRin)
		D2CommonItemTblsFindItemByCode(544106866, &sgdwItemRin);
	if (!sgdwItemDgr)
		D2CommonItemTblsFindItemByCode(544368484, &sgdwItemDgr);
	ptGamble = (NPCGAMBLELIST *)D2CommonItemTblsGetGambleItems();
	if (!ptGamble)
		return;
	nItems = 0;
#line 2311
	ptOwn = (NPCPLAYERINV *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCPLAYERINV));
	ptOwn->ptInventory = (void *)D2CommonINVENTORYCreate(ptGame->pMemPool, 0, 6, 0, 0);
	ptOwn->dwUnitId = hPlayer->dwId;
	ptOwn->ptNext = pInv->ptPlayerInvs;
	pInv->ptPlayerInvs = ptOwn;
	nLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL);
	ptSeed = SUnitProxyGetSeed(ptGame);
	while (nItems < NPC_GAMBLEITEMS)
	{
		nRoll = (int)D2CommonSeedRand(ptSeed, 10) + nLevel - 5;
		if (nRoll < 5)
			nItemLevel = 5;
		else
		{
			nItemLevel = nRoll;
			if (nRoll >= 99)
				nItemLevel = 99;
		}
		dwRow = ptGamble->pdwRows[ptGamble->anLevelCount[nItemLevel] ? D2CommonSeedRand(ptSeed, ptGamble->anLevelCount[nItemLevel]) : 0];
		nQuality = 4;
		nRoll = (int)D2CommonSeedRand(ptSeed, 10000);
		if (nRoll > 8500 && nRoll < 9200)
			nQuality = 6;
		else if (nRoll >= 9200 && nRoll < 9700)
			nQuality = 5;
		else if (nRoll >= 9700)
			nQuality = 7;
		hItem = ITEMSCreate(hNpc, dwRow, ptGame, 4, nQuality, 0, nItemLevel, FALSE, 0, 0);
		if (hItem)
		{
			nItems++;
			D2CommonITEMSDataSetPage(hItem, 0);
			SUnitNpcRestoreItem(ptGame, hItem, NULL);
			D2CommonITEMSDataSetFlags(hItem, 16, 0);
#line 2359
			D2CommonINVENTORYCheckDebug(hNpc->ptInventory);
#line 2346
			if (!ITEMSModePlaceCursorItem(ptGame, hNpc, hItem->dwId, (int)D2CommonUnitGetX(hItem), (int)D2CommonUnitGetY(hItem), TRUE, FALSE, ptOwn->ptInventory))
			{
				ITEMSFree(ptGame, hItem);
				return;
			}
		}
	}
}

void __fastcall SUnitNpcTellThreat(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	gdwNpcHealerId = hNpc->dwId;
	if (hNpc->dwClassId == 148 || hNpc->dwClassId == 178 || hNpc->dwClassId == 405 || hNpc->dwClassId == 255)
		SUnitNpcHeal(ptGame, hUnit, hNpc);
}

void __fastcall SUnitNpcHeal(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc)
{
	void *ptState;
	DWORD dwMax;
	BOOL fChanged;
	BOOL fCured;
	int i;

	if (D2CommonStatsGetState(hPlayer, 31))
		D2CommonStatsUnitSetActiveStateBit(hPlayer, 31, 0);
	if (SUnitGetInteractUnit(ptGame, hPlayer) != hNpc)
		return;
	fChanged = FALSE;
	dwMax = D2CommonStatsUnitCalcMaxHp(hPlayer);
	if ((DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_LIFE) < dwMax)
	{
		D2CommonStatsUnitSetValue(hPlayer, STAT_LIFE, dwMax);
		PlrMsgStatChanged(hPlayer, STAT_LIFE, (int)dwMax, hPlayer);
		fChanged = TRUE;
	}
	dwMax = D2CommonStatsUnitCalcMaxMana(hPlayer);
	if ((DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_MANA) < dwMax)
	{
		D2CommonStatsUnitSetValue(hPlayer, STAT_MANA, dwMax);
		PlrMsgStatChanged(hPlayer, STAT_MANA, (int)dwMax, hPlayer);
		fChanged = TRUE;
	}
	dwMax = D2CommonStatsUnitCalcMaxStamina(hPlayer);
	if ((DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_STAMINA) < dwMax)
	{
		D2CommonStatsUnitSetValue(hPlayer, STAT_STAMINA, dwMax);
		PlrMsgStatChanged(hPlayer, STAT_STAMINA, (int)dwMax, hPlayer);
		fChanged = TRUE;
	}
	ptState = (void *)D2CommonStatsFindListByState(hPlayer, 2);
	if (ptState)
	{
		D2CommonStatsUnitUnlinkList(hPlayer, ptState);
		D2CommonStatsListFree(ptState);
		fChanged = TRUE;
	}
	ptState = (void *)D2CommonStatsFindListByState(hPlayer, 1);
	if (ptState)
	{
		D2CommonStatsUnitUnlinkList(hPlayer, ptState);
		D2CommonStatsListFree(ptState);
		fChanged = TRUE;
	}
	fCured = FALSE;
	for (i = 0; i < NPC_STATES; i++)
	{
		if (D2CommonStatsGetState(hPlayer, i) && D2CommonStatsTestStateSharedListBase(i))
		{
			ptState = (void *)D2CommonStatsFindListByState(hPlayer, i);
			if (ptState)
			{
				D2CommonStatsUnitUnlinkList(hPlayer, ptState);
				D2CommonStatsListFree(ptState);
				fCured = TRUE;
			}
		}
	}
	if (fCured)
		fChanged = TRUE;
	PlayerPetsForEach(ptGame, hPlayer, SUnitNpcHealPet, &fChanged);
	if (fChanged == TRUE)
		SUnitSetEvent(hNpc, 10, NULL);
}

void __fastcall SUnitNpcHealPet(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, void *pArg)
{
	void *ptState;
	int nLife;
	int nMax;
	BOOL fCured;
	int i;

	(void)ptGame;
	(void)hPlayer;
	nLife = D2CommonStatsUnitGetValue(hPet, STAT_LIFE);
	nMax = D2CommonStatsUnitCalcMaxHp(hPet);
	if (nLife < nMax)
	{
		D2CommonStatsUnitSetValue(hPet, STAT_LIFE, nMax);
		*(BYTE *)pArg = 1;
	}
	fCured = FALSE;
	for (i = 0; i < NPC_STATES; i++)
	{
		if (D2CommonStatsGetState(hPet, i) && D2CommonStatsTestStateSharedListBase(i))
		{
			ptState = (void *)D2CommonStatsFindListByState(hPet, i);
			if (ptState)
			{
				D2CommonStatsUnitUnlinkList(hPet, ptState);
				D2CommonStatsListFree(ptState);
				fCured = TRUE;
			}
		}
	}
	if (fCured)
		*(BYTE *)pArg = 1;
}

void __fastcall SUnitNpcBuyHeal(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hNpc;
	UNIT *hInteract;
	BOOL fHurt;
	DWORD dwMax;
	int nPrice;
	int nGold;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	if (!hNpc || hInteract != hNpc)
		return;
	fHurt = FALSE;
	dwMax = D2CommonStatsUnitCalcMaxHp(hPlayer);
	if ((DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_LIFE) != dwMax)
		fHurt = TRUE;
	nPrice = (int)D2CommonUnitGetCombinedStatDelta(hPlayer);
	if (!nPrice)
		nPrice = 1;
	dwMax = D2CommonStatsUnitCalcMaxMana(hPlayer);
	if ((DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_MANA) != dwMax)
		fHurt = TRUE;
	dwMax = D2CommonStatsUnitCalcMaxStamina(hPlayer);
	if ((DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_STAMINA) == dwMax && !fHurt)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOHEAL, (DWORD)-1, 0);
		return;
	}
	if (D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK) + (DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD) >= (DWORD)nPrice)
	{
		if (!SUnitNpcPayGoldI(hPlayer, nPrice))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
		SUnitNpcHeal(ptGame, hPlayer, hNpc);
		NPCSENDRESULT(hPlayer, NPCRESULT_HEALED, (DWORD)-1, 0);
	}
	else
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
}

void __fastcall SUnitNpcLeave(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	SUnitResetInteract(hUnit);
	MonsterAIRemoveThreat(ptGame, hUnit, ((MONSTERDATA *)hNpc->uTypeData)->pptThreats);
}

void __fastcall SUnitNpcGiveHire(GAME *ptGame, UNIT *hUnit, DWORD dwNpcClass)
{
	NPCHIREGIVENPACKET tPacket;
	NPCPROXY *pInv;
	MONPETDESC *ptHires;
	UNIT *hHire;
	int nFirst;
	int nLast;
	int nHireClass;
	int nId;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpc(ptGame, dwNpcClass, &nIndex);
	if (!pInv)
		return;
	ptHires = pInv->ptHires;
	if (!ptHires)
		return;
	if (dwNpcClass == NPCCLASS_HIRE2)
	{
		nLast = HIREID_2_LAST;
		nFirst = HIREID_2_FIRST;
		nHireClass = HIRECLASS_2;
	}
	else if (dwNpcClass == NPCCLASS_HIRE3)
	{
		nLast = HIREID_3_LAST;
		nFirst = HIREID_3_FIRST;
		nHireClass = HIRECLASS_3;
	}
	else
	{
		nLast = HIREID_1_LAST;
		nFirst = HIREID_1_FIRST;
		nHireClass = HIRECLASS_1;
	}
	for (nId = nFirst; nId <= nLast; nId++)
	{
		i = nId - nFirst;
		if (i >= NPCHIRE_COUNT)
			break;
		if (ptHires[i].dwHired == 1 || ptHires[i].dwOffered != 1)
			continue;
		tPacket.bCmd = SCMD_HIREGIVEN;
		tPacket.wKind = 2;
		tPacket.wId = ptHires[i].wHireId;
		ptHires[i].dwHired = 1;
		SCmdSendQuestCommand(SUnitGetClient(hUnit), (const struct SCMDCOPY15 *)&tPacket);
		hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 4, 0);
		if (!hHire)
		{
			hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 6, 0);
			if (!hHire)
			{
				hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 12, 0);
				if (!hHire)
					return;
			}
		}
		MonsterAIPetInit(ptGame, hUnit, hHire, &ptHires[i]);
		break;
	}
	SUnitNpcRenewHires(ptGame, dwNpcClass, pInv);
}

BOOL __fastcall SUnitNpcCanTakeItem(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, BOOL fOwn )
{
	NPCPROXY *pInv;
	NPCVISIT *ptVisit;
	NPCPLAYERINV *ptOwn;
	void *hNode;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv)
	{
		ptVisit = SUnitProxyAddVisit(ptGame, pInv, hPlayer);
		dwUnitId = hPlayer->dwId;
		if (ptVisit && ptVisit->bOwnStock)
		{
			if (fOwn)
				return TRUE;
			for (ptOwn = SUnitProxyFindNpcOf(ptGame, hNpc, (int *)&fOwn)->ptPlayerInvs; ptOwn; ptOwn = ptOwn->ptNext)
			{
				if (ptOwn->dwUnitId == dwUnitId)
				{
					for (hNode = D2CommonINVENTORYGetCategoryListHead(ptOwn->ptInventory); hNode; hNode = (void *)D2CommonINVENTORYNodeGetNext(hNode))
					{
						if ((UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode) == hItem)
							return TRUE;
					}
					return FALSE;
				}
			}
		}
#line 2920
		else if (D2CommonITEMSDataTestFlags(hItem, 16))
#line 2579
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

extern void __fastcall SUnitNpcSelectSkill(UNIT *hUnit, int nSkill);
__inline void __fastcall SUnitNpcSelectSkill(UNIT *hUnit, int nSkill)
{
	DWORD hOldSkill;

	hOldSkill = D2CommonOrdinal10854((DWORD)hUnit);
	if ((int)D2CommonOrdinal10881((DWORD)nSkill) > 0)
		D2CommonOrdinal10853((DWORD)hUnit, hOldSkill);
}
