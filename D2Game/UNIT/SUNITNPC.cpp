#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\SUNITNPC.CPP"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrMsg.h"
#include "../PLAYER/Player.h"
#include "../UNIT/Party.h"
#include "../GAME/Targets.h"
#include "../AI/AiGeneral.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q3.h"
#include "SUnit.h"
#include "sunitproxy.h"
#include "SUNITNPC.h"
#include "../SKILLS/Skills.h"
#include "FogImports.h"
#include "UnitStat.h"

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

#define NPC_STATES				160
#define NPC_MAXFAILED			32
#define NPC_GAMBLEITEMS			14
#define NPC_GAMBLETRIES			100

#define SCMD_NPCRESULT			42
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
#define NPCCLASS_HIRE4			367
#define NPCCLASS_HIRE5			515
#define NPCHIRE_MAX				69
#define PETTYPE_HIRELING		7
#define NUM_ITEM_TYPES			103
#define ITEMCODE_NONE			538976304
#define HIRE_OFFERS				10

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
static DWORD sgdwItemAmu = 0;
DWORD gdwNpcHealerId;

#define NPCSENDRESULT(hPlayer, bResult, dwId, bField01) \
	SCmdSendNpcResult(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), SCMD_NPCRESULT, (bResult), \
		(DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD), (dwId), (bField01)); \

#define NPC_ACTS				5

struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};
typedef struct HIREOFFER HIREOFFER;

struct HIRELINGTXT
{
	int id;
	int Class;
	int act;
	int difficulty;
	int seller;
	int gold;
	int level;
	int exp_lvl;
	int hp;
	int hp_lvl;
	int defense;
	int def_lvl;
	int str;
	int str_lvl;
	int dex;
	int dex_lvl;
	int ar;
	int ar_lvl;
	int share;
	int dmg_min;
	int dmg_max;
	int dmg_lvl;
	int resist;
	int resist_lvl;
	int defaultchance;
	int head;
	int torso;
	int weapon;
	int shield;
	int nSkill[6];
	int chance[6];
	int chanceperlvl[6];
	BYTE bSkillMode[6];
	BYTE skilllevel[6];
	BYTE lvlperlvl[6];
	BYTE hiredesc;
	BYTE unobserved_cf[328 - 207];
	WORD wNameFirst;
	WORD wNameLast;
};
typedef struct HIRELINGTXT HIRELINGTXT;

struct ITEMSTXTUPGRADE
{
	BYTE unobserved_000[332];
	DWORD ubercode;
	DWORD ultracode;
};
#define ITEMSTXTUP(ptItemsTxt)	((struct ITEMSTXTUPGRADE *)(ptItemsTxt))

static BYTE sgabStorePages[NUM_ITEM_TYPES] =
{
	255, 255, 0, 0, 255, 3, 3, 3, 3, 3, 3, 3, 3, 3, 255, 0,
	0, 255, 3, 0, 3, 3, 3, 255, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 0, 3, 255, 3, 3, 1, 1, 1, 1, 1, 1,
	1, 1, 0, 0, 3, 3, 3, 1, 1, 1, 3, 3, 3, 3, 3, 3,
	3, 3, 3, 1, 1, 0, 0, 0, 0, 0, 3, 0, 3, 3, 3, 3,
	3, 3, 3, 3, 3, 1, 1, 1, 1, 0, 0
};

void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner);
void __fastcall SUnitNpcReviveHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId);
BOOL __fastcall SUnitNpcCureStates(UNIT *hUnit);
void __fastcall SUnitNpcRepairEach(GAME *ptGame, UNIT *hItem, UNIT *hOwner);

static __inline int __fastcall SUnitNpcGetHireRange(int nNpcClass, int *pnFirst, int *pnLast, int *pnHireClass)
{
	HIRELINGTXT *ptHireStats;

	ptHireStats = (HIRELINGTXT *)D2CommonMonsterTblsFindHirelingBySeller(nNpcClass, 0, NULL);
#line 56
	D2ASSERT(ptHireStats);
	*pnFirst = ptHireStats->wNameFirst;
	*pnLast = ptHireStats->wNameLast;
	if (pnHireClass)
		*pnHireClass = ptHireStats->Class;
	return *pnLast - *pnFirst + 1;
}

void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost);
void __fastcall ITEMSModeFillTome(GAME *ptGame, UNIT *hUnit, UNIT *hTome, int nCount);
void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit);
void __fastcall A5Q1SetDone(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q4RewardTaken(GAME *ptGame, UNIT *hPlayer);
BOOL __fastcall PlayerPetsReleaseHeld(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);

void __fastcall SUnitNpcVisitStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC, BOOL fOwn); static __inline void SUnitNpcShowItem(UNIT *hNpc, UNIT *hItem)
{
	hItem->dwFlags |= 4;
#line 227
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		D2CommonITEMSDataSetFlags(hItem, 1, 1);
	D2CommonUnitSetChanged(hNpc, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hNpc->ptInventory, hItem);
}
#line 2521
static void * SUnitNpcInventory(UNIT *h)
{
	return h->ptInventory;
}

#line 2298
static __inline BOOL __fastcall SUnitNpcPayGoldI(GAME *ptGame, UNIT *hPlayer, int nPrice)
{
	int nGold;

	nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
	if (D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK) + nGold < nPrice)
		return FALSE;
	if (nPrice <= nGold)
	{
		UnitStatAdd(hPlayer, STAT_GOLD, -nPrice);
		return TRUE;
	}
	UnitStatAdd(hPlayer, STAT_GOLD, -nGold);
	UnitStatAdd(hPlayer, STAT_GOLDBANK, nGold - nPrice);
	return TRUE;
}

#line 92

#line 573
void __fastcall SUnitNpcInitHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	D2SEED *ptSeed;
	int nFirst;
	int nLast;
	int nCount;
	int nId;
	int nOffer;
	int nStart;
	int i;

	if (pInv->ItemList.bHiresDrawn)
		return;
	pInv->ItemList.bHiresDrawn = 1;
	ptSeed;
	if (pInv->ptHires)
		return;
#line 76
	ptHires = (MONPETDESC *)D2ALLOCPOOL(ptGame->pMemPool, NPCHIRE_MAX * sizeof(MONPETDESC));
	pInv->ptHires = ptHires;
	for (nCount = 0; nCount < (int)(NPCHIRE_MAX * sizeof(MONPETDESC) / sizeof(DWORD)); nCount++)
		((DWORD *)ptHires)[nCount] = 0;
	ptSeed = SUnitProxyGetSeed(ptGame);
	ptHires = pInv->ptHires;
	nCount = SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, NULL);
	for (nId = nFirst; nId <= nLast; nId++)
	{
		i = nId - nFirst;
		if (i >= nCount)
			break;
		ptHires[i].wHireId = (WORD)(i + nFirst);
		ptHires[i].dwSeed = D2CommonSeedNext(ptSeed);
		ptHires[i].dwHired = 0;
		ptHires[i].dwOffered = 0;
	}
	for (nOffer = 0; nOffer < HIRE_OFFERS; nOffer++)
	{
		i = (int)D2CommonSeedRand(ptSeed, nCount);
		nStart = i;
		for (;;)
		{
			if (!ptHires[i].dwOffered && !ptHires[i].dwHired)
			{
				ptHires[i].dwOffered = 1;
				break;
			}
			i++;
			if (i >= nCount)
				i = 0;
			if (i == nStart)
				return;
		}
	}
}

#line 485
void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	int nQuantity;
	int nDurability;
	int nStat;
	int nPacked;

	if (!D2CommonITEMSTestRepairable(hItem))
		return;
	if (D2CommonITEMSGetTypeThrowable(hItem) && D2CommonITEMSGetTypeStackable(hItem))
	{
		nQuantity = D2CommonITEMSGetTypeMaxStack(hItem);
		D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
		if (hOwner)
#line 146
			SCmdSendItemStat(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
	}
	for (nStat = 204; nStat <= 213; nStat++)
	{
		int nSkill;
		int nLevel;
		int nCharges;
		int nMaxCharges;

		nPacked = D2CommonStatsUnitGetValue(hItem, nStat);
		if (!nPacked)
			break;
		D2CommonITEMSUnpackCharges(nPacked, &nSkill, &nLevel, &nCharges, &nMaxCharges);
		if (nCharges < nMaxCharges)
		{
			D2CommonITEMSSetCharges(hItem, nStat, nPacked, nMaxCharges, 0, 64);
			if (hOwner && hOwner->ptInventory)
			{
				void *ptNode;

				ptNode = (void *)D2CommonINVENTORYListFindNode(hOwner->ptInventory, hItem);
				if (ptNode && D2CommonINVENTORYNodeGetCategory(ptNode) == 3 && hItem->dwMode == 1)
					D2CommonSkillsUpdateItemSkills(hOwner, hItem, 0);
#line 182
				SCmdSendItemStat(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hItem, 1, nStat, D2CommonStatsUnitGetValue(hItem, nStat));
			}
		}
	}
#line 190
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
#line 202
			SCmdSendItemStat(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hItem, 1, STAT_DURABILITY, nDurability);
	}
}

#line 2540
void __fastcall SUnitNpcRepairEach(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	SUnitNpcRestoreItem(ptGame, hItem, hOwner);
}

#line 808
UNIT *__fastcall SUnitNpcCreateStockItem(UNIT *hNPC, DWORD dwCode, GAME *ptGame, BOOL fAdd, int nQuality, int nLevel, int nPlrLevel)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hItem;
	BOOL fOk;
	BYTE bPage;
	DWORD dwRow;
	DWORD dwRoll;
	DWORD dwNewCode;
	D2SEED *ptSeed;
	const char *pszName;
	int i;
	int j;

#line 354
	D2ASSERT(ptGame);
#line 355
	D2ASSERT(hNPC);
	ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsFindItemByCode(dwCode, &dwRow);
	dwNewCode = dwCode;
	if (ptGame->bDifficultyLevel > 0 && nPlrLevel > 25)
	{
		if (ptGame->bDifficultyLevel == 1)
		{
			ptSeed = SUnitProxyGetSeed(ptGame);
			dwRoll = D2CommonSeedRand(ptSeed, 100000);
			if (dwRoll < (DWORD)(nLevel * 64 + 4000) && ITEMSTXTUP(ptItemsTxt)->ubercode && ITEMSTXTUP(ptItemsTxt)->ubercode != ITEMCODE_NONE)
			{
				D2CommonItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ubercode, &dwRow);
				dwNewCode = ITEMSTXTUP(ptItemsTxt)->ubercode;
			}
			else if (ptItemsTxt->NightmareUpgrade != 544766072)
			{
				D2CommonItemTblsFindItemByCode(ptItemsTxt->NightmareUpgrade, &dwRow);
				dwNewCode = ptItemsTxt->NightmareUpgrade;
			}
		}
		else
		{
			ptSeed = SUnitProxyGetSeed(ptGame);
			dwRoll = D2CommonSeedRand(ptSeed, 100000);
			if (ptGame->fExpansion && dwRoll < (DWORD)(nLevel * 16 + 1000) && ITEMSTXTUP(ptItemsTxt)->ultracode && ITEMSTXTUP(ptItemsTxt)->ultracode != ITEMCODE_NONE)
			{
				D2CommonItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ultracode, &dwRow);
				dwNewCode = ITEMSTXTUP(ptItemsTxt)->ultracode;
			}
			else if (dwRoll < (DWORD)(nLevel * 128 + 5000) && ITEMSTXTUP(ptItemsTxt)->ubercode != ITEMCODE_NONE && ITEMSTXTUP(ptItemsTxt)->ubercode)
			{
				D2CommonItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ubercode, &dwRow);
				dwNewCode = ITEMSTXTUP(ptItemsTxt)->ubercode;
			}
			if (ptItemsTxt->HellUpgrade != 544766072)
			{
				D2CommonItemTblsFindItemByCode(ptItemsTxt->HellUpgrade, &dwRow);
				dwNewCode = ptItemsTxt->HellUpgrade;
			}
		}
	}
	hItem = NULL;
	for (i = 0; i < 2; i++)
	{
		for (j = 0; ; )
		{
			fOk = TRUE;
			hItem = ITEMSCreate(hNPC, dwRow, ptGame, 4, nQuality, 0, 1, nLevel, FALSE, 0, 0);
			if (D2CommonITEMSDataGetModType(hItem) == 1)
			{
				pszName = (const char *)D2CommonItemTblsGetLowQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
				if (!_stricmp(pszName, "Cracked"))
				{
					ITEMSFree(ptGame, hItem);
					hItem = NULL;
					fOk = FALSE;
				}
			}
			j++;
			if (fOk)
				break;
			if (j >= 5)
				return NULL;
		}
		if (dwNewCode != D2CommonITEMSGetTypeCode(hItem))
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
		bPage = D2CommonITEMSGetStorePage(hItem);
		if (bPage == 255)
		{
			ITEMSFree(ptGame, hItem);
			return NULL;
		}
		((void (__stdcall *)(UNIT *, BYTE))D2CommonITEMSDataSetPageRaw)(hItem, bPage);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
#line 460
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNPC, hItem->dwId, (int)D2CommonUnitGetX(hItem), (int)D2CommonUnitGetY(hItem), TRUE, TRUE, NULL))
		{
			if (bPage == 1)
			{
				D2CommonITEMSDataSetPage(hItem, 2);
#line 466
				if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNPC, hItem->dwId, (int)D2CommonUnitGetX(hItem), (int)D2CommonUnitGetY(hItem), TRUE, TRUE, NULL))
				{
					D2CommonITEMSDataSetFlags(hItem, 16, 1);
					if (fAdd)
						SUnitNpcShowItem(hNPC, hItem);
					return hItem;
				}
			}
			SUnitProxyGiveItem(hNPC, ptGame, hItem, 0);
			return NULL;
		}
		D2CommonITEMSDataSetFlags(hItem, 16, 1);
		if (fAdd)
			SUnitNpcShowItem(hNPC, hItem);
	}
	return hItem;
}

#line 93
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
#line 508
	FogErrorManagerLog("Error at line %d of file %s", __LINE__, D2_THIS_FILE);
}

void __fastcall SUnitNpcReleaseItem(UNIT *hNPC  , UNIT *hItem , GAME *ptGame  , BOOL fToNpc)
{
	int nResult;

#line 517
	D2ASSERT(ptGame);
#line 518
	D2ASSERT(hNPC);
#line 519
	D2ASSERT(hItem);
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
	MONPETDESC *ptHires;
	DWORD dwClassId;
	int nIndex;
	int nFirst;
	int nLast;
	int nCount;
	int i;

	(void)ptGame;
	(void)bFirst;
	if (hNpc->dwClassId != NPCCLASS_HIRE1 && hNpc->dwClassId != NPCCLASS_HIRE2 && hNpc->dwClassId != NPCCLASS_HIRE5 && hNpc->dwClassId != NPCCLASS_HIRE3)
		return;
	SCmdSendCmd(ptClient, SCMD_HIRELIST);
	pInv = SUnitProxyFindNpcOf(ClientGetGame(ptClient), hNpc, &nIndex);
	if (!pInv)
		return;
	dwClassId = hNpc->dwClassId;
	if (!pInv->ItemList.bHiresDrawn)
		SUnitNpcInitHires(ClientGetGame(ptClient), dwClassId, pInv);
	ptHires = pInv->ptHires;
	nCount = SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, NULL);
	for (i = 0; i < nCount; i++)
	{
		if (ptHires[i].dwOffered && !ptHires[i].dwHired)
			SUnitNpcSendHireI(ptClient, ptHires[i].wHireId, ptHires[i].dwSeed);
	}
}

#line 113
static __inline int SUnitNpcStockLevelI(GAME *ptGame, int nPlrLevel, UNIT *hNpc)
{
	NPCPROXY *pInv;
	int nLevel;
	int nIndex;

	if (ptGame->bDifficultyLevel)
		nLevel = nPlrLevel;
	else
	{
		pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
		if (pInv)
		{
			int anLevelCap[NPC_ACTS] = { 12, 20, 28, 36, 45 };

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
	return nLevel;
}

void __fastcall SUnitNpcFillStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, NPCSTATE *pList)
{
	NPCPROXY *pNPCNode;
	D2SEED *ptSeed;
	int nPlrLevel;
	int nLevel;
	int nFailed;
	int nIndex;
	int nBonus;
	int i;
	DWORD dwCount;
	DWORD j;
	DWORD dwRoll;
	int nQuality;
	UNIT *hItem;
	ITEMSTXT *ptItemsTxt;

	ptSeed = SUnitProxyGetSeed(ptGame);
	pList->dwTick = GetTickCount();
	nFailed = 0;
	pNPCNode = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pNPCNode)
	{
		nPlrLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL);
		nLevel = SUnitNpcStockLevelI(ptGame, nPlrLevel + 5, hNpc);
		for (i = 0; i < pNPCNode->ItemList.nItemStats; i++)
		{
			int nRow;
			int nMagicRow;

			ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsFindItemByCode(pList->pItemStats[i].dwClassId, &nRow);
			if (ptItemsTxt->level > nLevel)
				continue;
			if (nLevel >= 25)
				dwCount = 0;
			else
				dwCount = D2CommonSeedBetween(ptSeed, pNPCNode->ItemList.pItemStats[i].Min, pNPCNode->ItemList.pItemStats[i].Max + 1);
			if (ptItemsTxt->wVersion > ptGame->wField50New)
				continue;
			for (j = 0; j < dwCount; j++)
			{
				nQuality = 2;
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
				if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pItemStats[i].dwClassId, ptGame, TRUE, nQuality, nLevel, nPlrLevel))
					nFailed++;
				if (nFailed > NPC_MAXFAILED)
					return;
			}
			D2CommonItemTblsFindItemByCode(pList->pItemStats[i].dwClassId, &nMagicRow);
			if (D2CommonITEMSTestTypeBitfieldFirstBit(nMagicRow) == 1 && pList->pItemStats[i].MagicLvl <= nLevel)
			{
				nBonus = 1;
				if (nLevel >= 25)
					nBonus = D2CommonSeedBetween(ptSeed, 1, 3) + 1;
				dwCount = D2CommonSeedBetween(ptSeed, pNPCNode->ItemList.pItemStats[i].MagicMin, pNPCNode->ItemList.pItemStats[i].MagicMax + nBonus);
				for (; dwCount > 0; dwCount--)
				{
					if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pItemStats[i].dwClassId, ptGame, TRUE, 4, nLevel, nPlrLevel))
						nFailed++;
				}
			}
		}
		for (i = 0; i < pNPCNode->ItemList.nPermItems; i++)
		{
			int nRow;

			hItem = SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pnPermItems[i], ptGame, TRUE, 2, nLevel, nPlrLevel);
			if (hItem)
			{
				ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsFindItemByCode(pList->pnPermItems[i], &nRow);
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
#line 804
	D2ASSERT(pNPCNode != NULL);
}

#line 3079
static __inline void SUnitNpcSendStockItem(UNIT *hNPC, UNIT *hItem)
{
	hItem->dwFlags |= 4;
#line 821
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		D2CommonITEMSDataSetFlags(hItem, 1, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
}

#line 828
void __fastcall SUnitNpcOpenTrade(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC  , BOOL fFirst, BOOL fOwn)
{
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	void *hNode;
	void *hNext;
	void *hInventory;
	UNIT *hItem;
	int nIndex;

	if (!hNPC)
		return;
	pInv = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex);
	if (!pInv)
		return;
	pInv->dwTradeOpened = 1;
	pInv->dwUnitId = hNPC->dwId;
	SUnitNpcVisitStock(ptGame, hPlayer, hNPC, fOwn);
	if (hNPC->dwClassId == NPCCLASS_HIRE1 || hNPC->dwClassId == NPCCLASS_HIRE5 || hNPC->dwClassId == NPCCLASS_HIRE2)
		return;
	if (fFirst && !fOwn)
	{
		ptState = &pInv->ItemList;
		if (ptState->bRenewPending)
		{
			ptState->bRenewPending = 0;
			SUnitProxyResetNpc(ptGame, pInv, hNPC);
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
			SUnitNpcSendStockItem(hNPC, hItem);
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
				SUnitNpcSendStockItem(hNPC, hItem);
			}
		}
	}
}

#line 206
static __inline BOOL SUnitNpcIsPermItem(GAME *ptGame, UNIT *hNpc, UNIT *hItem)
{
	NPCPROXY *pInv;
	DWORD dwCode;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
		return FALSE;
	dwCode = D2CommonITEMSGetTypeCode(hItem);
	if (ptGame->bDifficultyLevel > 0)
	{
		if (dwCode == ' 4ph' || dwCode == ' 5ph')
			return TRUE;
	}
	for (i = 0; i < pInv->ItemList.nPermItems; i++)
	{
		if (dwCode == pInv->ItemList.pnPermItems[i])
			return TRUE;
	}
	return FALSE;
}

static __inline void SUnitNpcTakeCharges(UNIT *hPlayer, void *ptSkill, int nSkill, int nCharges)
{
	if (nCharges <= 0)
	{
		if ((void *)D2CommonUnitGetRightSkill(hPlayer) == ptSkill)
			SkillsSetCurrent(hPlayer, FALSE, SKILL_ATTACK, -1);
		nCharges = 0;
	}
	D2CommonSkillsSetNodeCount(ptSkill, nCharges);
#line 1125
	SCmdSendSkillState(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), (BYTE)hPlayer->eType, hPlayer->dwId, (WORD)nSkill, (BYTE)nCharges);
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
	int nPrice;
	int nLevel;
	int nMaxDurability;
	int nMaxStack;
	int nIndex;
	BYTE bPage;
	DWORD bDifficulty;
	CLIENT *ptClient;
	void *ptQuest;
	const char *pszLowQuality;
	NPCPROXY *ptProxy;

	(void)dwUnused4;
#line 1274
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hNpc || hInteract != hNpc)
	{
#line 1281
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
#line 1290
		NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
		return;
	}
	if (!hItem || hItem->dwMode != wItemMode)
	{
#line 1295
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!D2CommonITEMSTestSellable(hItem))
	{
#line 1304
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL);
	bDifficulty = ptGame->bDifficultyLevel;
	ptQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[bDifficulty];
	nPrice = D2CommonITEMSGetPrice(hItem, bDifficulty, ptQuest, hNpc->dwClassId, 1, nLevel);
	fSellable = TRUE;
	if (D2CommonITEMSDataGetModType(hItem) == 1)
	{
		pszLowQuality = (const char *)D2CommonItemTblsGetLowQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
		if (!_stricmp(pszLowQuality, "Cracked"))
			fSellable = FALSE;
	}
#line 1334
	if (D2CommonITEMSDataTestFlags(hItem, 256))
		fSellable = FALSE;
	if (D2CommonITEMSGetType(hItem) == ITEMTYPE_7)
		fSellable = FALSE;
#line 1343
	if (D2CommonITEMSDataTestFlags(hItem, 16777216))
		fSellable = FALSE;
#line 1347
	if (D2CommonITEMSDataTestFlags(hItem, 4194304))
		fSellable = FALSE;
#line 1351
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		fSellable = FALSE;
	ptProxy = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	ptVisit = SUnitProxyAddVisit(ptGame, ptProxy, hPlayer);
	if (ptVisit->bOwnStock)
		fSellable = FALSE;
	hCopy = NULL;
	if (fSellable && !SUnitNpcIsPermItem(ptGame, hNpc, hItem))
	{
		hCopy = ITEMSDuplicate(ptGame, hItem, hNpc, TRUE);
		D2CommonUnitSetMode(hCopy, 4);
	}
	if (fSellable && hCopy)
	{
		bPage = D2CommonITEMSGetStorePage(hCopy);
		if (bPage == 255)
			ITEMSFree(ptGame, hCopy);
		else
		{
			D2CommonITEMSDataSetPage(hCopy, bPage);
#line 1383
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, hCopy->dwId, (int)D2CommonUnitGetX(hCopy), (int)D2CommonUnitGetY(hCopy), TRUE, TRUE, NULL))
			{
				if (bPage == 1)
				{
					D2CommonITEMSDataSetPage(hCopy, 2);
#line 1389
					if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, hCopy->dwId, (int)D2CommonUnitGetX(hCopy), (int)D2CommonUnitGetY(hCopy), TRUE, TRUE, NULL))
						ITEMSFree(ptGame, hCopy);
					else
					{
						D2CommonITEMSDataSetFlags(hCopy, 16, 1);
						SUnitNpcShowItem(hNpc, hCopy);
						nMaxDurability = D2CommonStatsUnitCalcMaxDurability(hCopy);
						D2CommonStatsUnitSetValue(hCopy, STAT_DURABILITY, nMaxDurability);
						nMaxStack = D2CommonITEMSGetTypeMaxStack(hCopy);
						D2CommonStatsUnitSetValue(hCopy, STAT_QUANTITY, nMaxStack);
					}
				}
				else
					ITEMSFree(ptGame, hCopy);
			}
			else
			{
				D2CommonITEMSDataSetFlags(hCopy, 16, 1);
				SUnitNpcShowItem(hNpc, hCopy);
				nMaxDurability = D2CommonStatsUnitCalcMaxDurability(hCopy);
				D2CommonStatsUnitSetValue(hCopy, STAT_DURABILITY, nMaxDurability);
				nMaxStack = D2CommonITEMSGetTypeMaxStack(hCopy);
				D2CommonStatsUnitSetValue(hCopy, STAT_QUANTITY, nMaxStack);
			}
		}
	}
	if (wItemMode == 0)
	{
		DWORD dwFlags;

		if (D2CommonOrdinal10731((DWORD)hItem, ITEMTYPE_16))
		{
			int nSkill;

			nSkill = ((BOOKSTXT *)D2CommonItemTblsGetBook((WORD)D2CommonITEMSDataGetMagicSuffixAt(hItem, 0)))->skillscrolloffset;
			if (nSkill >= 0)
			{
				ptSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hPlayer, nSkill);
				if (ptSkill)
				{
					SUnitNpcTakeCharges(hPlayer, ptSkill, nSkill, (int)D2CommonSkillsGetNodeCount(ptSkill) - 1);
				}
			}
		}
		else if (D2CommonOrdinal10731((DWORD)hItem, ITEMTYPE_12))
		{
			int Count;
			int nSkill;

			Count = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
#line 1430
			D2ASSERT(Count >= 0);
			if (Count)
			{
				nSkill = ((BOOKSTXT *)D2CommonItemTblsGetBook((WORD)D2CommonITEMSDataGetMagicSuffixAt(hItem, 0)))->skillbookoffset;
				if (nSkill >= 0)
				{
					ptSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hPlayer, nSkill);
					if (ptSkill)
					{
						SUnitNpcTakeCharges(hPlayer, ptSkill, nSkill, (int)D2CommonSkillsGetNodeCount(ptSkill) - Count);
					}
				}
			}
		}
#line 1437
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		dwFlags = 0;
		D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
		D2CommonITEMSDataSetPreviousPage(hItem, D2CommonITEMSDataGetPageRaw((DWORD)hItem));
		SCmdSendItemFromGrid(ptClient, hPlayer, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hPlayer, hItem, FALSE);
	}
	else if (wItemMode == 4)
	{
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
#line 1454
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
	}
	else
	{
		int nLoc;

		ITEMSModeUnequipToCursor(ptGame, hPlayer, D2CommonITEMSGetCategoryRaw((DWORD)hItem), TRUE, &nLoc);
	}
	ITEMSAddGold(ptGame, hPlayer, nPrice);
#line 1467
	NPCSENDRESULT(hPlayer, NPCRESULT_SOLD, dwItemId, 3);
}

#line 1951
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

#line 2354
void __fastcall SUnitNpcHireOffer(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, WORD wHire)
{
	HIREOFFER tOffer;
	NPCPROXY *pInv;
	MONPETDESC *ptHire;
	UNIT *hHire;
	int nHireClass;
	DWORD dwHireClass;
	DWORD dwClassId;
	int nLevel;
	int nIndex;
	int nFirst;
	int nLast;
	int nAct;
	int nDifficulty;
	void *pQuest;
	int nThreats;
	THREATNODE **pptThreats;

	nLevel = SUnitNpcStockLevelI(ptGame, D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL), hNpc);
	D2CommonUnitGetPlrInfo(hPlayer);
	if (hNpc->dwClassId == NPCCLASS_HIRE5)
	{
		pQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pQuest, 36, 0))
		{
#line 1567
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
			return;
		}
	}
	if (hNpc->dwClassId == NPCCLASS_HIRE1 && nLevel < 8)
	{
		pQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pQuest, 2, 0))
		{
#line 1578
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
			return;
		}
	}
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
	{
#line 1591
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	dwClassId = hNpc->dwClassId;
	SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, &nHireClass);
	dwHireClass = nHireClass;
	if ((int)wHire < nFirst || (int)wHire > nLast)
	{
#line 1606
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	ptHire = &pInv->ptHires[wHire - nFirst];
	if (ptHire->wHireId != wHire)
	{
#line 1620
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (ptHire->dwHired)
	{
#line 1627
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nAct = D2CommonMonsterKillsLogClassify(0, ptHire->wHireId);
	nDifficulty = ptGame->bDifficultyLevel;
	if (!D2CommonMonsterKillsLogRollHireling(hPlayer, ptHire->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, tOffer.nCost))
	{
#line 1653
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	hHire = MonsterSpawnNear(ptGame, hNpc, dwHireClass, 1, 4, 0);
	if (!hHire)
	{
		hHire = MonsterSpawnNear(ptGame, hPlayer, dwHireClass, 1, 4, 0);
		if (!hHire)
		{
#line 1665
			NPCSENDRESULT(hPlayer, NPCRESULT_NOHIRE, (DWORD)-1, 0);
			return;
		}
	}
	ptHire->dwHired = 1;
	MonsterAIPetInit(ptGame, hPlayer, hHire, 65535, ptHire, FALSE);

	pptThreats = ((MONSTERDATA *)hNpc->uTypeData)->pptThreats;
	nThreats = MonsterAICountThreats(pptThreats);
#line 1676
	SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hNpc, (nThreats <= 1));
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, hHire->dwId, 0);
	SUnitNpcRenewHires(ptGame, dwClassId, pInv);
}

#line 1470
void __fastcall SUnitNpcFetchHireling(GAME *ptGame, UNIT *hPlayer)
{
	if (PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0))
		PlayerPetsWarp(ptGame, hPlayer, D2CommonUnitGetX(hPlayer), D2CommonUnitGetY(hPlayer));
}

void __fastcall SUnitNpcWakeHireling(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling)
{
	UNIT *hOld;

	if (!hHireling || !hPlayer)
		return;
	hOld = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0);
	if (hOld)
	{
		AiSetOwner(ptGame, hOld, (DWORD)-1, 1, 0, 0);
		PlayerPetsRemove(ptGame, hPlayer, hOld->dwId, FALSE);
		D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hOld), 1, hOld->dwId);
		SUnitFree(ptGame, hOld);
	}
	D2CommonUnitSetMode(hHireling, 1);
	D2CommonStatsUnitSetValue(hHireling, STAT_LIFE, D2CommonStatsUnitCalcMaxHp(hHireling));
	PlayerPetsReleaseHeld(ptGame, hPlayer, hHireling);
	TargetsAddToList(ptGame, hHireling, 0, hPlayer->nTargetListNo);
	D2CommonStatsUnitSetActiveStateBit(hHireling, 1, 0);
	D2CommonStatsUnitSetActiveStateBit(hHireling, 107, 0);
	D2CommonStatsUnitSetActiveStateBit(hHireling, 154, 0);
	hHireling->dwFlags0 |= 67239950;
	hHireling->dwFlags &= ~262144;
	PlayerPetsWarp(ptGame, hPlayer, D2CommonUnitGetX(hPlayer), D2CommonUnitGetY(hPlayer));
	MonsterAIHirelingSendStats(ptGame, hPlayer, 0);
}

UNIT *__fastcall SUnitNpcRestoreHire(GAME *ptGame, UNIT *hPlayer, WORD wHire, DWORD dwSeed, WORD wHireId, DWORD dwHireClass, BOOL fDead)
{
	HIRELINGTXT *ptHireStats;
	MONPETDESC *ptHire;
	MONPETDESC tDesc;
	NPCPROXY *ptProxy;
	UNIT *hHire;
	int nAct;
	int nSeller;
	int nFirst;
	int nIndex;

	nAct = D2CommonMonsterKillsLogClassify(0, wHire);
	if (!ptGame->fExpansion && (nAct < 0 || hPlayer->bAct != nAct))
		return NULL;
	if (wHireId != 65535)
		ptHireStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(wHireId, 1);
	else
		ptHireStats = (HIRELINGTXT *)D2CommonMonsterTblsFindNextHireling(nAct, ptGame->bDifficultyLevel, NULL);
#line 1759
	D2ASSERT(ptHireStats);
	nFirst = ptHireStats->wNameFirst;
	nSeller = ptHireStats->seller;
	if (!dwHireClass)
		dwHireClass = ptHireStats->Class;
	if (wHire < ptHireStats->wNameFirst || wHire > ptHireStats->wNameLast)
		wHire = ptHireStats->wNameFirst;
	ptProxy = SUnitProxyFindNpc(ptGame, nSeller, &nIndex);
	ptHire = ptProxy->ptHires;
	if (ptHire)
	{
		ptHire += wHire - nFirst;
		if (!ptHire->dwOffered)
			ptHire->dwHired = 1;
	}
	hHire = SUnitCreate(UNIT_MONSTER, dwHireClass, 0, 0, ptGame, NULL, 1, fDead ? 12 : 1, 0);
	if (!hHire)
		return NULL;
	tDesc.dwSeed = dwSeed;
	tDesc.wHireId = wHire;
	MonsterAIPetInit(ptGame, hPlayer, hHire, wHireId, &tDesc, fDead);
	return hHire;
}

#line 2291
static __inline void *SUnitNpcQuestRecordI(GAME *ptGame, UNIT *hPlayer)
{
	return ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

#line 2315
UNIT *__fastcall SUnitNpcFindStackFor(GAME *ptGame, UNIT *hPlayer, UNIT *hItem, int *pnRoom)
{
	void *hInventory;
	UNIT *hStack;
	int nQuantity;
	int nMax;

	*pnRoom = 1;
	hInventory = hPlayer->ptInventory;
	do
	{
		if (!hInventory || !D2CommonITEMSGetTypeStackable(hItem) || !D2CommonITEMSAutoStacks(hItem))
			break;
		nMax = D2CommonITEMSGetTypeMaxStack(hItem);
		hStack = NULL;
		for (;;)
		{
			hStack = (UNIT *)D2CommonINVENTORYFindEquippedStack(hInventory, hItem, hStack);
			if (!hStack)
				break;
			if (!D2CommonITEMSTestCanStack(hItem, hStack))
				continue;
			nQuantity = D2CommonStatsUnitGetValue(hStack, STAT_QUANTITY);
			nMax = D2CommonITEMSGetTypeMaxStack(hStack);
			if (nQuantity >= nMax)
				continue;
			*pnRoom = nMax - nQuantity;
			return hStack;
		}
		for (;;)
		{
			hStack = (UNIT *)D2CommonINVENTORYFindGridStack(hInventory, hItem, hStack);
			if (!hStack)
				break;
			if (!D2CommonITEMSTestCanStack(hItem, hStack))
				continue;
			nQuantity = D2CommonStatsUnitGetValue(hStack, STAT_QUANTITY);
			nMax = D2CommonITEMSGetTypeMaxStack(hStack);
			if (nQuantity >= nMax)
				continue;
			*pnRoom = nMax - nQuantity;
			return hStack;
		}
		*pnRoom = nMax;
	} while (0);
	return NULL;
}

void __fastcall SUnitNpcBuyItem(GAME *ptGame  , UNIT *hPlayer, UNIT *hNpc, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5, BOOL fFill)
{
	UNIT *hItem;
	UNIT *hNew;
	UNIT *hWeapon;
	UNIT *hStack;
	void *hInventory;
	void *hOwnInventory;
	int nPrice;
	int nLevel;
	int nGold;
	int nGoldBank;
	int nQuantity;
	int nFill;
	int nSaved;
	int nMax;
	DWORD dwClassId;
	DWORD dwWeaponType;
	int nResult;
	BYTE fEquip;
	int nMode;
	BOOL fPlaced;
	BOOL fBought;
	PLRINFO *ptInfo;

	(void)dwUnused3;
	(void)dwUnused5;
#line 1942
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem != NULL)
	{
		nMode = (WORD)dwItemMode;
		if (nMode == 0)
		{
			if (!ITEMSIsInInventory(hNpc, hItem, NULL))
			{
#line 1958
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return;
			}
		}
		else if (nMode == 2)
		{
			hOwnInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
			if (hOwnInventory)
			{
				if (ITEMSIsInInventory(hNpc, hItem, hOwnInventory) != 1)
				{
#line 1972
					NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
					return;
				}
			}
			else
			{
#line 1978
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return;
			}
		}
		nLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL);
		nPrice = (int)D2CommonITEMSGetPrice(hItem, ptGame->bDifficultyLevel, SUnitNpcQuestRecordI(ptGame, hPlayer), hNpc->dwClassId, nMode, nLevel);
		nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
		nGoldBank = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK);
		if (nPrice > nGold + nGoldBank)
		{
#line 2000
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		hInventory = hPlayer->ptInventory;
		if (D2CommonINVENTORYGetCursorItem(hInventory))
		{
#line 2044
			NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, (DWORD)-1, 0);
			return;
		}
		if (!SUnitNpcIsPermItem(ptGame, hNpc, hItem))
			fFill = FALSE;
		if (D2CommonOrdinal10731((DWORD)hItem, ITEMTYPE_16))
		{
			UNIT *hTome;
			int nRoom;
			int nCount;

			hTome = ITEMSModeFindTomeFor(ptGame, hPlayer, hItem, &nRoom);
			if (hTome)
			{
				nCount = 1;
				if (fFill)
				{
					nCount = (DWORD)(nGold + nGoldBank) / (DWORD)nPrice;
					if (nCount > nRoom)
						nCount = nRoom;
				}
				if (!SUnitNpcPayGoldI(ptGame, hPlayer, nCount * nPrice))
				{
#line 2077
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
					return;
				}
				ITEMSModeFillTome(ptGame, hPlayer, hTome, nCount);
				SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
#line 2086
				NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hTome->dwId, 5);
				return;
			}
		}
		nQuantity = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
		if (fFill && D2CommonITEMSAutoStacks(hItem))
		{
			int nRoom;

			nSaved = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
			D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, 1);
			nPrice = (int)D2CommonITEMSGetPrice(hItem, ptGame->bDifficultyLevel, SUnitNpcQuestRecordI(ptGame, hPlayer), hNpc->dwClassId, 0, nLevel);
			D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, nSaved);
			nMax = (DWORD)(nGold + nGoldBank) / (DWORD)nPrice;
			hStack = SUnitNpcFindStackFor(ptGame, hPlayer, hItem, &nRoom);
			nFill = D2Min(nRoom, nMax);
			if (hStack)
			{
				nFill = D2Min(nRoom, nMax);
				if (nFill <= 0)
				{
#line 2111
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
					return;
				}
				if (!SUnitNpcPayGoldI(ptGame, hPlayer, nFill * nPrice))
				{
#line 2116
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
					return;
				}
				SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
				D2CommonStatsUnitAddValue(hStack, STAT_QUANTITY, nFill);
#line 2123
				SCmdSendItemStat(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hStack, 1, STAT_QUANTITY, D2CommonStatsUnitGetValue(hStack, STAT_QUANTITY));
#line 2125
				NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hStack->dwId, 5);
				return;
			}
			nQuantity = D2Max(nFill, 1);
			nPrice *= nQuantity;
		}
		fPlaced = FALSE;
		fBought = FALSE;
		if (!D2CommonITEMSTestAutobeltOrFits(hInventory, hItem))
			fFill = FALSE;
		while (!fBought || fFill)
		{
			nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
			nGoldBank = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK);
			hNew = ITEMSDuplicate(ptGame, hItem, hNpc, TRUE);
			if (hNew == NULL)
			{
#line 2158
				NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
				return;
			}
			if (fFill && D2CommonITEMSGetTypeStackable(hNew) && nQuantity)
				D2CommonStatsUnitSetValue(hNew, STAT_QUANTITY, nQuantity);
			if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
			{
#line 2169
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
				return;
			}
			ptInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
			ptInfo->dwBoughtItemId = hNew->dwId;
			D2CommonUnitSetMode(hNew, 4);
			dwClassId = hNew->dwClassId;
			if (D2CommonITEMSTestAutobeltOrFits(hInventory, hNew))
			{
				fPlaced = ITEMSModePutInBelt(ptGame, hPlayer, hNew->dwId, 0, TRUE, &nResult);
				if (!fPlaced)
					fFill = FALSE;
			}
			if (!fPlaced)
			{
				fEquip = TRUE;
				hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
				dwWeaponType = D2CommonUnitGetItemFlagsWord(hPlayer);
				if (dwClassId == gdwItemCqv && hWeapon && dwWeaponType != 7)
					fEquip = FALSE;
				if (dwClassId == gdwItemAqv && hWeapon && dwWeaponType != 1)
					fEquip = FALSE;
				if (hWeapon && D2CommonOrdinal10731((DWORD)hNew, 45))
					fEquip = FALSE;
				if (!hWeapon && (dwClassId == gdwItemCqv || dwClassId == gdwItemAqv))
					fEquip = FALSE;
				if (fEquip)
					fPlaced = ITEMSModeEquipFromGround(ptGame, hPlayer, hNew, FALSE);
				if (!fPlaced && !fBought)
				{
					D2CommonITEMSDataSetPage(hNew, 0);
#line 2225
					fPlaced = ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, hNew->dwId, 0, 0, TRUE, TRUE, NULL);
				}
			}
			if (!fPlaced)
			{
				if (nGold - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD))
					UnitStatAdd(hPlayer, STAT_GOLD, nGold - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD));
				if (nGoldBank - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK))
					UnitStatAdd(hPlayer, STAT_GOLDBANK, nGoldBank - D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK));
				ITEMSFree(ptGame, hNew);
				if (!fBought)
				{
#line 2241
					NPCSENDRESULT(hPlayer, NPCRESULT_NOROOM, (DWORD)-1, 0);
				}
				return;
			}
			SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
			D2CommonITEMSDataSetFlags(hNew, 2, 1);
#line 2263
			NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hNew->dwId, 4);
			fBought = TRUE;
		}
		return;
	}
#line 1948
	NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
}

#line 1783
void __fastcall SUnitNpcBuy(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5, BOOL fFill)
{
	UNIT *hInteract;
	UNIT *hNpc;

#line 2280
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		SUnitNpcBuyItem(ptGame, hPlayer, hNpc, dwItemId, dwUnused3, dwItemMode, dwUnused5, fFill);
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

#line 1989
void __fastcall SUnitNpcReviveHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hHireling;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
	{
#line 2305
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	switch (hNpc->dwClassId)
	{
	case NPCCLASS_HIRE1:
	case NPCCLASS_HIRE2:
	case NPCCLASS_HIRE3:
	case NPCCLASS_HIRE4:
	case NPCCLASS_HIRE5:
		break;
	default:
#line 2320
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	hHireling = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 1);
	if (!hHireling)
	{
#line 2327
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, D2CommonMonsterKillsLogCalcReviveCost(hHireling)))
	{
#line 2340
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	hHireling->dwFlags0 &= ~65536;
	D2CommonUnitSetMode(hHireling, 1);
	D2CommonStatsUnitSetValue(hHireling, STAT_LIFE, D2CommonStatsUnitCalcMaxHp(hHireling));
	SUnitNpcWakeHireling(ptGame, hPlayer, hHireling);
#line 2349
	SCmdSendHirelingHeld(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), 65535, 0);
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, hHireling->dwId, 0);
}

#line 1681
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
#line 2365
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

__inline void __fastcall SUnitNpcRenewHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	int nFirst;
	int nLast;
	int nCount;
	int nLeft;
	int i;

	ptHires = pInv->ptHires;
	nLeft = 0;
	nCount = SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, NULL);
	for (i = 0; i < nCount; i++)
	{
		if (ptHires[i].dwOffered && !ptHires[i].dwHired)
			nLeft++;
	}
	if (nLeft)
		return;
#line 1544
	D2FREEPOOL(ptGame->pMemPool, pInv->ptHires);
	pInv->ptHires = NULL;
	pInv->ItemList.bHiresDrawn = 0;
	SUnitNpcInitHires(ptGame, dwClassId, pInv);
}

static __inline BOOL SUnitNpcItemNeedsRepairI(UNIT *hItem, int nMax, int nDurability)
{
	int nQuantity;
	int fFull;

	if (D2CommonITEMSGetTypeStackable(hItem) && D2CommonITEMSGetTypeThrowable(hItem) && !D2CommonITEMSTestEthereal(hItem))
	{
		nQuantity = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
		if (nQuantity < (int)D2CommonITEMSGetTypeMaxStack(hItem))
			return TRUE;
	}
	if (D2CommonITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	if (nMax && nDurability < nMax)
		return TRUE;
	return FALSE;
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
	int nLevel;
	DWORD dwPerPoint;
	int nPoints;
	int nNew;

#line 2380
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
	{
#line 2389
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (hNpc->dwClassId != 257 && hNpc->dwClassId != 154 && hNpc->dwClassId != 178 && hNpc->dwClassId != 511 && hNpc->dwClassId != 253)
	{
#line 2402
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
#line 2414
			NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
			return;
		}
		if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
		{
#line 2421
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		D2CommonITEMSGetAllRepairCosts(ptGame, hPlayer, hNpc->dwClassId, ptGame->bDifficultyLevel, SUnitNpcQuestRecordI(ptGame, hPlayer), SUnitNpcRepairEach);
		NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
		return;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || !ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
#line 2434
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nMax = D2CommonStatsUnitCalcMaxDurability(hItem);
	nDurability = D2CommonStatsUnitGetValue(hItem, STAT_DURABILITY);
	if (!D2CommonITEMSTestRepairable(hItem))
	{
#line 2455
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!SUnitNpcItemNeedsRepairI(hItem, nMax, nDurability))
	{
#line 2483
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nLevel = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL);
	dwDifficulty = ptGame->bDifficultyLevel;
	pQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[dwDifficulty];
	nPrice = (int)D2CommonITEMSGetPrice(hItem, dwDifficulty, pQuest, hNpc->dwClassId, 3, nLevel);
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
	{
		nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD);
		if (nMax > nDurability)
		{
			dwPerPoint = ((DWORD)nPrice << 10) / (DWORD)(nMax - nDurability);
			if (nGold > 0 && (int)dwPerPoint < nGold << 10 && (int)dwPerPoint > 0)
			{
				nPoints = (nGold << 10) / (int)dwPerPoint;
#line 2511
				if (!D2CommonITEMSDataTestFlags(hItem, 256))
				{
					if (SUnitNpcPayGoldI(ptGame, hPlayer, nGold))
					{
						nNew = nMax < nPoints + nDurability ? nMax : nPoints + nDurability;
						D2CommonStatsUnitSetValue(hItem, STAT_DURABILITY, nNew);
#line 2518
						SCmdSendItemStat(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hItem, 1, STAT_DURABILITY, nNew);
						NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
						return;
					}
				}
			}
#line 2524
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
#line 2528
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	SUnitNpcRestoreItem(ptGame, hItem, hPlayer);
#line 2536
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
}

#line 2526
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
	{
#line 2563
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	pRec = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (D2CommonStepTestGridBit(pRec, 4, 0) != 1)
	{
		pRec = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (D2CommonStepTestGridBit(pRec, 4, 1) != 1)
		{
			nCost *= 100;
			if (!SUnitNpcPayGoldI(ptGame, hPlayer, nCost))
			{
#line 2578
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
#line 2595
			if (!D2CommonITEMSDataTestFlags(hItem, 16))
#line 2468
				ITEMSModeMarkHandItem(ptGame, hPlayer, hItem);
		}
	}
#line 2604
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIREDALL, (DWORD)-1, 0);
	return;

refused:
#line 2552
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

void __fastcall SUnitNpcInteract(GAME *ptGame, UNIT *hPlayer, DWORD dwAction, DWORD dwNpcId, DWORD dwItemId)
{
	UNIT *hNpc;
	DWORD dwClassId;
	DWORD dwWaypoint;
	BOOL fFirst;
	void *pRecord;
	NPCREWARDPACKET tPacket;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || !hPlayer)
		return;
	dwClassId = hNpc->dwClassId;
	if (!((MONSTATSTXT *)D2CommonMonsterTblsGetStats(dwClassId))->bInteract)
		return;
	if (!hNpc->uTypeData || !((MONSTERDATA *)hNpc->uTypeData)->pptThreats)
		return;
	fFirst = FALSE;
	if (MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats) == 1)
		fFirst = TRUE;
	if (dwAction == 1)
	{
		switch (hNpc->dwClassId)
		{
		case 147:
		case 148:
		case 154:
		case 177:
		case 178:
		case 199:
		case 202:
		case 252:
		case 253:
		case 254:
		case 255:
		case 257:
		case 405:
		case 511:
		case 512:
		case 513:
			MonsterAIAckThreat(hNpc, hPlayer);
			SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, FALSE);
			return;
		}
		return;
	}
	if (dwAction == 2)
	{
		switch (hNpc->dwClassId)
		{
		case 147:
		case 199:
		case 254:
		case 405:
		case 512:
		case 514:
			MonsterAIAckThreat(hNpc, hPlayer);
			SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, TRUE);
			return;
		}
		return;
	}
	if (dwAction == 3)
	{

#line 2688
		SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hNpc, (MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats) <= 1));
		return;
	}
	if (dwClassId == 154)
	{
		ITEMCREATE tCreate;
		int nLevel;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nGold;
		BYTE fPersonalized;
		char szName[100];

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
#line 2697
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 3, 1))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!D2CommonITEMSTestModifiable(hItem))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		ITEMSFillCreate(ptGame, &tCreate, hItem, 0);
		tCreate.dwRollFlags |= (D2CommonITEMSTestEthereal(hItem) ? 4 : 2) | 32;
		tCreate.wVersion = ptGame->wField50New;
		fPersonalized = FALSE;
		if (D2CommonITEMSMaskFlags(D2CommonITEMSDataGetFlags(hItem), 16777216))
		{
			fPersonalized = TRUE;
			strcpy(szName, D2CommonITEMSGetNameBuffer(hItem));
		}
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		tCreate.dwQuality = 6;
		nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
		if (nLevel > 5)
			nLevel += 4;
		tCreate.nLevel = nLevel;
		hReward = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (!hReward)
			tPacket.bResult = 7;
		else
		{
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			D2CommonITEMSDataSetPage(hReward, 0);
			if (fPersonalized)
			{
				D2CommonITEMSDataSetFlags(hReward, 16777216, 1);
				D2CommonITEMSSetNameBuffer(hReward, szName);
			}
#line 2763
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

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
					nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
					UnitStatAdd(hPlayer, STAT_GOLD, nGold);
				}
			}
			A1Q3Deactivate(ptGame, hPlayer);
			tPacket.bResult = 6;
		}
		SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
		return;
	}
	if (dwClassId == 511)
	{
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nGold;
		D2SEED *ptSeed;
		int nSockets;
		int nQuality;

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
#line 2808
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 35, 1))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!D2CommonITEMSTestSocketable(hItem))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		hReward = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (!hReward)
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			D2CommonITEMSDataSetFlags(hReward, 2048, 1);
			nSockets = D2CommonITEMSGetTypeGemSockets(hReward);
			nQuality = D2CommonITEMSDataGetModType(hReward);
			switch (nQuality)
			{
			case 4:
				if (nSockets >= 2)
					nSockets = 2;
				ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hReward);
				nSockets = (nSockets ? D2CommonSeedRand(ptSeed, nSockets) : 0) + 1;
				break;
			case 5:
			case 6:
			case 7:
			case 8:
				if (nSockets >= 1)
					nSockets = 1;
				break;
			}
			D2CommonITEMSAddGemSockets(hReward, nSockets);
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			D2CommonITEMSDataSetPage(hReward, 0);
#line 2898
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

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
					nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
					UnitStatAdd(hPlayer, STAT_GOLD, nGold);
				}
			}
			A5Q1SetDone(ptGame, hPlayer);
			tPacket.bResult = 6;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			return;
		}
		tPacket.bResult = 7;
		SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
		ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
		return;
	}
	if (dwClassId == 512)
	{
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nGold;

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
#line 2939
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 38, 1))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!D2CommonITEMSTestNameable(hItem))
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return;
		}
		hReward = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (!hReward)
		{
			tPacket.bResult = 7;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
		}
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			D2CommonITEMSDataSetPage(hReward, 0);
#line 2975
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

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
					nGold = D2CommonStatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
					UnitStatAdd(hPlayer, STAT_GOLD, nGold);
				}
			}
			D2CommonITEMSDataSetFlags(hReward, 16777216, 1);
			D2CommonITEMSSetNameBuffer(hReward, D2CommonUnitGetPlrInfo(hPlayer));
			A5Q4RewardTaken(ptGame, hPlayer);
			tPacket.bResult = 6;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			return;
		}
		tPacket.bResult = 7;
		SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
		ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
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
	if (dwClassId == 264)
	{
		if (dwAction)
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 5);
		return;
	}
	if (dwClassId == NPCCLASS_HIRE4)
	{
		if (dwAction)
			return;
		if (!ptGame->fExpansion)
			return;
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!D2CommonStepTestGridBit(pRecord, 26, 0))
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, 109, 0);
		QuestsChangedLevel(ptGame, hPlayer, (QUESTLEVELMSG *)hNpc, 109, 103);
		if (D2CommonWaypointGetLevelIndex(109, &dwWaypoint))
		{
			WORD *pwWaypoints = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];

			D2CommonWaypointSetField(pwWaypoints, dwWaypoint);
		}
		return;
	}
	if (dwClassId != 520)
		return;
	if (dwAction)
		return;
	PlrMsgWarpToLevel(ptGame, hPlayer, 103, 5);
}

#line 826

#line 885
void __fastcall SUnitNpcMarkBought(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;
	PLRINFO *pInfo;

	pInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (pInfo->dwBoughtItemId == dwItemId)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
#line 3123
		if (hItem && !D2CommonITEMSDataTestFlags(hItem, 16))
#line 1102
			ITEMSModeMarkHandItem(ptGame, hPlayer, hItem);
	}
}

DWORD __fastcall SUnitNpcUpgradeGamble(GAME *ptGame, DWORD dwRow, int nItemLevel)
{
	ITEMSTXT *ptItemsTxt;
	ITEMSTXT *ptUpgrade;
	D2SEED *ptSeed;
	DWORD dwUberCode;
	DWORD dwUltraCode;
	DWORD dwUberRow;
	DWORD dwUltraRow;
	int nChance;

	if (!ptGame->fExpansion)
		return dwRow;
	ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsGetItemStats(dwRow);
	if (!ptItemsTxt)
		return dwRow;
	dwUberCode = ITEMSTXTUP(ptItemsTxt)->ubercode;
	dwUltraCode = ITEMSTXTUP(ptItemsTxt)->ultracode;
	if (dwUberCode == ITEMCODE_NONE || !dwUberCode)
		return dwRow;
	ptUpgrade = (ITEMSTXT *)D2CommonItemTblsFindItemByCode(dwUberCode, &dwUberRow);
	if (!ptUpgrade)
		return dwRow;
	nChance = (nItemLevel - ptUpgrade->level) * 100 / 2 + 1;
	if (nChance <= 0)
		return dwRow;
	ptSeed = SUnitProxyGetSeed(ptGame);
	if ((int)D2CommonSeedRand(ptSeed, 10000) < nChance)
		return dwUberRow;
	if (ITEMSTXTUP(ptItemsTxt)->ultracode == ITEMCODE_NONE || !ITEMSTXTUP(ptItemsTxt)->ultracode)
		return dwRow;
	ptUpgrade = (ITEMSTXT *)D2CommonItemTblsFindItemByCode(dwUltraCode, &dwUltraRow);
	if (!ptUpgrade)
		return dwRow;
	nChance = (nItemLevel - ptUpgrade->level) * 100 / 4 + 1;
	if (nChance <= 0)
		return dwRow;
	if ((int)D2CommonSeedRand(ptSeed, 10000) < nChance)
		return dwUltraRow;
	return dwRow;
}

void __fastcall SUnitNpcFillGamble(GAME *ptGame, UNIT *hNpc, UNIT *hPlayer, NPCPROXY *pInv )
{
	NPCGAMBLELIST *ptGamble;
	NPCPLAYERINV *ptOwn;
	D2SEED *ptSeed;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	DWORD dwRow;
	int nItems;
	int nLevel;
	int nItemLevel;
	int nQuality;
	int nRoll;

	if (!sgdwItemRin)
		D2CommonItemTblsFindItemByCode(544106866, &sgdwItemRin);
	if (!sgdwItemAmu)
		D2CommonItemTblsFindItemByCode(544566625, &sgdwItemAmu);
	ptGamble = (NPCGAMBLELIST *)D2CommonItemTblsGetGambleItems();
	if (!ptGamble)
		return;
	nItems = 0;
#line 3205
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
		if (!ptGame->fExpansion)
		{
			ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(dwRow);
#line 3231
			D2ASSERT(ptItemStats);
			if (ptItemStats->wVersion >= 100)
				continue;
		}
		nQuality = 4;
		if (nItems < 2)
		{
			if (nItems == 0)
				dwRow = sgdwItemRin;
			else
				dwRow = sgdwItemAmu;
		}
		dwRow = SUnitNpcUpgradeGamble(ptGame, dwRow, nItemLevel);
		nRoll = (int)D2CommonSeedRand(ptSeed, 100000);
		if (nRoll >= 92000)
		{
			if (nRoll < 99989)
				nQuality = 6;
			else if (nRoll < 99999)
				nQuality = 5;
			else
				nQuality = 7;
		}
		hItem = ITEMSCreate(hNpc, dwRow, ptGame, 4, nQuality, 0, 1, nItemLevel, FALSE, 0, 0);
		if (!hItem)
			continue;
		nItems++;
		D2CommonITEMSDataSetPage(hItem, 0);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
		D2CommonITEMSDataSetFlags(hItem, 16, 0);
#line 3279
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, hItem->dwId, (int)D2CommonUnitGetX(hItem), (int)D2CommonUnitGetY(hItem), TRUE, FALSE, ptOwn->ptInventory))
		{
			ITEMSFree(ptGame, hItem);
			return;
		}
	}
}

void __fastcall SUnitNpcVisitStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC, BOOL fOwn)
{
	NPCPROXY *pNpc;
	NPCSTATE *ptState;
	NPCPLAYERINV *ptOwn;
	DWORD dwClassId;
	BOOL fFound;
	DWORD dwPlayerId;
	int nIndex;

	if (!hNPC)
		return;
	dwClassId = hNPC->dwClassId;
	pNpc = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex);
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
					SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
					ptState->bStockFilled = 1;
				}
				if (!ptState->bHiresDrawn)
				{
					if (dwClassId == NPCCLASS_HIRE1 || dwClassId == NPCCLASS_HIRE5 || dwClassId == NPCCLASS_HIRE2 || dwClassId == NPCCLASS_HIRE3)
						SUnitNpcInitHires(ptGame, dwClassId, pNpc);
					ptState->bHiresDrawn = 1;
				}
			}
		}
	}
}

BOOL __fastcall SUnitNpcCureStates(UNIT *hUnit)
{
	void *ptState;
	BOOL fCured;
	int i;

	fCured = FALSE;
	for (i = 0; i < NPC_STATES; i++)
	{
		if (D2CommonStatsGetState(hUnit, i) && D2CommonStatsTestStateSharedListBase(i))
		{
			ptState = (void *)D2CommonStatsFindListByState(hUnit, i);
			if (ptState)
			{
				D2CommonStatsUnitUnlinkList(hUnit, ptState);
				D2CommonStatsListFree(ptState);
				fCured = TRUE;
			}
		}
	}
	return fCured;
}

#line 3425
void __fastcall SUnitNpcHealPet(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, void *pArg)
{
	void *ptState;
	int nLife;
	int nMax;

	(void)ptGame;
	(void)hPlayer;
	nLife = D2CommonStatsUnitGetValue(hPet, STAT_LIFE);
	nMax = D2CommonStatsUnitCalcMaxHp(hPet);
	if (nLife < nMax)
	{
		D2CommonStatsUnitSetValue(hPet, STAT_LIFE, nMax);
		*(BYTE *)pArg = 1;
	}
	if (SUnitNpcCureStates(hPet))
		*(BYTE *)pArg = 1;
	ptState = (void *)D2CommonStatsFindListByState(hPet, 2);
	if (ptState)
	{
		D2CommonStatsUnitUnlinkList(hPet, ptState);
		D2CommonStatsListFree(ptState);
		*(BYTE *)pArg = 1;
	}
	ptState = (void *)D2CommonStatsFindListByState(hPet, 1);
	if (ptState)
	{
		D2CommonStatsUnitUnlinkList(hPet, ptState);
		D2CommonStatsListFree(ptState);
		*(BYTE *)pArg = 1;
	}
}

#line 3374
void __fastcall SUnitNpcHeal(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc)
{
	void *ptState;
	DWORD dwMax;
	BOOL fChanged;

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
	if (SUnitNpcCureStates(hPlayer))
		fChanged = TRUE;
	PlayerPetsForEach(ptGame, hPlayer, SUnitNpcHealPet, &fChanged);
	if (fChanged == TRUE)
		SUnitSetEvent(hNpc, 10, NULL);
}

#line 3367
void __fastcall SUnitNpcTellThreat(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	gdwNpcHealerId = hNpc->dwId;
	if (hNpc->dwClassId == 148 || hNpc->dwClassId == 513 || hNpc->dwClassId == 178 || hNpc->dwClassId == 405 || hNpc->dwClassId == 255)
		SUnitNpcHeal(ptGame, hUnit, hNpc);
}

#line 3458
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
#line 3568
		NPCSENDRESULT(hPlayer, NPCRESULT_NOHEAL, (DWORD)-1, 0);
		return;
	}
	if (D2CommonStatsUnitGetValue(hPlayer, STAT_GOLDBANK) + (DWORD)D2CommonStatsUnitGetValue(hPlayer, STAT_GOLD) >= (DWORD)nPrice)
	{
		if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
		{
#line 3581
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
		SUnitNpcHeal(ptGame, hPlayer, hNpc);
#line 3594
		NPCSENDRESULT(hPlayer, NPCRESULT_HEALED, (DWORD)-1, 0);
	}
	else
#line 3588
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
}

void __fastcall SUnitNpcLeave(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	SUnitResetInteract(hUnit);
	MonsterAIRemoveThreat(ptGame, hUnit, ((MONSTERDATA *)hNpc->uTypeData)->pptThreats);
}

static __inline void SUnitNpcSendHireGivenI(UNIT *hUnit, MONPETDESC *ptHire)
{
	NPCHIREGIVENPACKET tPacket;

	tPacket.bCmd = SCMD_HIREGIVEN;
	tPacket.wKind = 2;
	tPacket.wId = ptHire->wHireId;
	ptHire->dwHired = 1;
#line 3759
	SCmdSendQuestCommand(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (const struct SCMDCOPY15 *)&tPacket);
}

void __fastcall SUnitNpcGiveHire(GAME *ptGame, UNIT *hUnit, DWORD dwNpcClass)
{
	HIRELINGTXT *ptHireStats;
	NPCPROXY *pInv;
	MONPETDESC *ptHires;
	UNIT *hHire;
	int nFirst;
	int nLast;
	int nCount;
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
	if (ptGame->fExpansion && PlayerPetsFind(ptGame, hUnit, PETTYPE_HIRELING, 1))
	{
		SUnitNpcRenewHires(ptGame, dwNpcClass, pInv);
		return;
	}
	if (!ptGame->fExpansion && PlayerPetsFind(ptGame, hUnit, PETTYPE_HIRELING, 0))
		return;
	ptHireStats = (HIRELINGTXT *)D2CommonMonsterTblsFindHirelingBySeller(dwNpcClass, ptGame->bDifficultyLevel, NULL);
#line 3722
	D2ASSERT(ptHireStats);
	nFirst = ptHireStats->wNameFirst;
	nLast = ptHireStats->wNameLast;
	nHireClass = ptHireStats->Class;
	nCount = nLast - nFirst + 1;
	nId = nFirst;
	while (nId <= nLast)
	{
		i = nId - nFirst;
		if (i >= nCount)
			break;
		if (ptHires[i].dwHired == 1)
		{
			nId++;
			continue;
		}
		if (ptHires[i].dwOffered == 1)
		{
			SUnitNpcSendHireGivenI(hUnit, &ptHires[i]);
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
			MonsterAIPetInit(ptGame, hUnit, hHire, 65535, &ptHires[i], FALSE);
			break;
		}
		nId++;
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
#line 3829
		else if (D2CommonITEMSDataTestFlags(hItem, 16))
#line 3469
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

#line 3485
