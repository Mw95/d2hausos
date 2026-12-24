/* The statement logic of PlrSave2WriteStats, the reader of the stat bits, the functions that write and load a character, that of the golem's item and PlrSave2SetSkill follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include <stdio.h>
#include <time.h>
#include <limits.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\PlrSave2.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Game.h"
#include "PlayerPets.h"
#include "PlrSave.h"
#include "../ITEMS/ItemMode.h"
#include "../GAME/SCmd.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/SUNITNPC.h"
#include "../MONSTER/Monster.h"
#include "Player.h"
#include "../QUESTS/QUESTS.h"
#include "Fog.h"
#include "UnitStat.h"
#include "MinMax.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "PlrIntro.h"
#include "../INVENTORY/InvMode.h"

#define SAVE2_MAGIC			0xAA55AA55
#define SAVE2_VERSION		96
#define SAVE2_VERSION_OLDSTATS	94
#define SAVE2_TAG_STATS		26215
#define SAVE2_TAG_SKILLS	26217
#define SAVE2_TAG_HIRELING	26218
#define SAVE2_TAG_GOLEM		26219
#define SAVE2_TAG_CORPSES	19786
#define HOTKEY_LEFT_FLAG	32768
#define IRON_GOLEM_CLASS	291

#pragma pack(push, 1)
struct SAVE2QUESTS
{
 	DWORD		dwTag;
 	DWORD		dwField04;
 	WORD		wSize;
 	BYTE		abQuests[3][96];
};
struct SAVE2WAYPOINTS
{
 	WORD		wTag;
 	DWORD		dwField02;
 	WORD		wSize;
 	WORD		awWaypoints[3][12];
};
struct SAVE2INTRO
{
 	WORD		wTag;
 	WORD		wSize;
 	DWORD		adwMet[3][2];
 	DWORD		adwIntroduced[3][2];
};
struct SAVE2CORPSE
{
 	DWORD		dwField00;
 	int			nX;
 	int			nY;
};
#pragma pack(pop)
typedef struct SAVE2QUESTS SAVE2QUESTS;
typedef struct SAVE2WAYPOINTS SAVE2WAYPOINTS;
typedef struct SAVE2INTRO SAVE2INTRO;
typedef struct SAVE2CORPSE SAVE2CORPSE;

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

void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct);

#define UnitGetStats(hUnit)	((hUnit)->hStats)

extern WORD PlrSave2GetItemIndex(UNIT *hPlayer, DWORD dwItemId); __inline WORD PlrSave2GetItemIndex(UNIT *hPlayer, DWORD dwItemId)
{
	void *ptNode;
	UNIT *hItem;
	int nIdx;

	if (dwItemId == -1)
		return 0;
	if (hPlayer->ptInventory == NULL)
		return 0;
	nIdx = 1;
	ptNode = INVENTORYGetCategoryListHead(hPlayer->ptInventory);
	while (ptNode)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (UnitGetId(hItem) == dwItemId)
		{
#line 386
			D2ASSERT(nIdx < SHRT_MAX);
			return (WORD)nIdx;
		}
		nIdx++;
	}
	return 0;
}

void __fastcall PlrSave2WriteHireling(GAME *ptGame, UNIT *hPlayer, SAVE2HEADER *ptHeader)
{
	UNIT *hHireling;
	PETDATA *ptData;
	HIRELINGTXT *ptMercStats;

	hHireling = PlayerPetsFind(ptGame, hPlayer, 7, TRUE);
	if (hHireling == NULL)
		return;
	ptData = PlayerPetsGetData(hPlayer, UnitGetId(hHireling));
	ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, ptData->dwField08New, StatsUnitGetValue(hHireling, STATS_LEVEL, 0));
	if (ptMercStats == NULL)
		return;
	ptHeader->tHire.dwSeed = ptData->dwSeed;
	ptHeader->tHire.wName = (WORD)ptData->dwHireId;
	ptHeader->tHire.wHireId = (WORD)ptData->dwField08New;
	ptHeader->tHire.dwExperience = StatsUnitGetValue(hHireling, STATS_EXPERIENCE, 0);
	ptHeader->tHire.dwFlags = 0;
	ptHeader->tHire.wName -= ptMercStats->wNameFirst;
	if (SUnitIsDead(hHireling))
		ptHeader->tHire.dwFlags |= 65536;
}

static int PlrSave2NameLength(const char *pszName, int nMax);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
__inline int PlrSave2GetClassSkillCount()
{
	return sgptDataTables->nMaxClassSkills;
}

static __inline int PlrSave2NameLength(const char *pszName, int nMax)
{
	const char *pszEnd;
	const char *psz;

	pszEnd = pszName + nMax;
	for (psz = pszName; psz < pszEnd; psz++)
	{
		if (!*psz)
			break;
	}
	if (psz >= pszEnd)
		return -1;
	return psz - pszName;
}

int __fastcall PlrSave2WriteHeader(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	SAVE2HEADER tHeader;
	BYTE *pbCur;
	BYTE *pbNext;
	CLIENT *hClient;
	const char *pszName;
	void *hSkill;
	int nSkill;
	DWORD dwSkillId;
	DWORD dwHand;
	DWORD dwItemId;
	BYTE bEmblemIcon;
	BYTE bEmblemColor1;
	BYTE bEmblemColor2;
	int i;

	pbCur = *ppbCur;
#line 433
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (hClient == NULL)
		return 2;
	pszName = ClientGetName(hClient);
	if (pszName == NULL)
		return 2;
	if (PlrSave2NameLength(pszName, 16) < 1)
		return 2;
	pbNext = pbCur + sizeof(tHeader);
	if (pbNext > pbEnd)
		return 1;
	memset(&tHeader, 0, sizeof(tHeader));
	tHeader.dwMagic = SAVE2_MAGIC;
	tHeader.dwVersion = SAVE2_VERSION;
	SStrCopy(tHeader.szName, pszName, 2147483647);
	tHeader.dwFlags = ClientGetFlags(hClient);
	if (ptGame->fExpansion)
		tHeader.dwFlags |= 32;
	if (ptGame->fLadder)
		tHeader.dwFlags |= 64;
	tHeader.bClass = (BYTE)ClientGetClass(hClient);
	tHeader.bLevel = (BYTE)StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	tHeader.dwCreateTime = ClientGetSaveField2c(hClient);
	tHeader.dwSaveTime = time(NULL);
	tHeader.dwField34 = ClientGetSaveField34(hClient);
	tHeader.dwSeed = ptGame->dwSeed;
	tHeader.bStats = 16;
	tHeader.bSkills = (BYTE)PlrSave2GetClassSkillCount();
#line 474
	if (ClientsGetWeaponSwitch(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__)))
		tHeader.dwWeaponSwitch |= 1;
	for (i = 0; i < 16; i++)
	{
		ClientGetPair(hClient, i, &nSkill, &dwHand, &dwItemId);
#line 488
		D2ASSERT(nSkill < HOTKEY_LEFT_FLAG);
		tHeader.awHotkeys[i][0] = (WORD)(nSkill | (dwHand ? HOTKEY_LEFT_FLAG : 0));
		tHeader.awHotkeys[i][1] = PlrSave2GetItemIndex(hPlayer, dwItemId);
	}
	hSkill = UnitGetLeftSkill(hPlayer);
	if (hSkill)
	{
#line 498
		tHeader.wLeftSkill = (WORD)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		tHeader.wLeftItem = PlrSave2GetItemIndex(hPlayer, SkillsGetNodeItemId(hSkill));
	}
	hSkill = UnitGetRightSkill(hPlayer);
#line 505
	tHeader.wRightSkill = (WORD)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	tHeader.wRightItem = PlrSave2GetItemIndex(hPlayer, SkillsGetNodeItemId(hSkill));
	UnitGetPlayerSwapLeftSkill(hPlayer, &dwSkillId, (int *)&dwItemId);
	tHeader.wSwapLeftSkill = (WORD)dwSkillId;
	tHeader.wSwapLeftItem = PlrSave2GetItemIndex(hPlayer, dwItemId);
	UnitGetPlayerSwapRightSkill(hPlayer, &dwSkillId, (int *)&dwItemId);
	tHeader.wSwapRightSkill = (WORD)dwSkillId;
	tHeader.wSwapRightItem = PlrSave2GetItemIndex(hPlayer, dwItemId);
	tHeader.abTown[ptGame->bDifficultyLevel] = ClientGetAct(hClient) | 128;
	memset(tHeader.abComponentGfx, 255, sizeof(tHeader.abComponentGfx));
	memset(tHeader.abComponentColors, 255, sizeof(tHeader.abComponentColors));
	INVENTORYWriteSaveHeaderItems(hPlayer, tHeader.abComponentGfx, tHeader.abComponentColors);
	PlrSave2WriteHireling(ptGame, hPlayer, &tHeader);
	ClientGetGuildEmblem(hClient, &bEmblemIcon, &bEmblemColor1, &bEmblemColor2);
	tHeader.bGuildEmblem = bEmblemIcon;
	memcpy(pbCur, &tHeader, sizeof(tHeader));
	*ppbCur = pbNext;
	return 0;
}

extern int PlrSave2WriteQuests(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd);
__inline int PlrSave2WriteQuests(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	SAVE2QUESTS tQuests;
	PLRINFO *ptPlrInfo;
	BYTE *pbCur;
	BYTE *pbNext;
	int i;

	pbCur = *ppbCur;
	pbNext = pbCur + sizeof(tQuests);
	if (pbNext > pbEnd)
		return 1;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo == NULL)
		return 2;
	memset(&tQuests, 0, sizeof(tQuests));
	tQuests.dwTag = 560951127;
	tQuests.dwField04 = 6;
	tQuests.wSize = sizeof(tQuests);
	for (i = 0; i < 3; i++)
		QuestRecordCopyOut(ptPlrInfo->apQuestRecords[i], tQuests.abQuests[i], 96, 1);
	memcpy(pbCur, &tQuests, sizeof(tQuests));
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2WriteWaypoints(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	SAVE2WAYPOINTS tWaypoints;
	PLRINFO *ptPlrInfo;
	BYTE *pbCur;
	BYTE *pbNext;
	int i;

	pbCur = *ppbCur;
	pbNext = pbCur + sizeof(tWaypoints);
	if (pbNext > pbEnd)
		return 1;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo == NULL)
		return 2;
	memset(&tWaypoints, 0, sizeof(tWaypoints));
	tWaypoints.wTag = 21335;
	tWaypoints.dwField02 = 1;
	tWaypoints.wSize = sizeof(tWaypoints);
	for (i = 0; i < 3; i++)
		WaypointExportHistory(ptPlrInfo->apwWaypoints[i], tWaypoints.awWaypoints[i]);
	memcpy(pbCur, &tWaypoints, sizeof(tWaypoints));
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2WriteIntro(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	SAVE2INTRO tIntro;
	PLRINFO *ptPlrInfo;
	BYTE *pbCur;
	BYTE *pbNext;
	int i;

	pbCur = *ppbCur;
	pbNext = pbCur + sizeof(tIntro);
	if (pbNext > pbEnd)
		return 1;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo == NULL)
		return 2;
	memset(&tIntro, 0, sizeof(tIntro));
	tIntro.wTag = 30465;
	tIntro.wSize = sizeof(tIntro);
	for (i = 0; i < 3; i++)
	{
		PlrIntroGetMetBits(ptPlrInfo->ptIntro[i], tIntro.adwMet[i]);
		PlrIntroGetIntroducedBits(ptPlrInfo->ptIntro[i], tIntro.adwIntroduced[i]);
	}
	memcpy(pbCur, &tIntro, sizeof(tIntro));
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2WriteStats(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	struct UNITSTATENTRY atEntries[512];
	BITBUFFER tBits;
	ITEMSTATCOSTTXT *ptStat;
	BYTE *pbCur;
	WORD wLayer;
	int nEntries;
	int nStat;
	int nValue;
	int nMin;
	int nMax;
	int i;

	pbCur = *ppbCur + 2;
	if (pbCur > pbEnd)
		return 1;
	*(WORD *)*ppbCur = SAVE2_TAG_STATS;
	BitManipInitBuffer(&tBits, pbCur, pbEnd - pbCur);
	if (UnitGetStats(hPlayer))
	{
		nEntries = StatsListGetEntries(UnitGetStats(hPlayer), atEntries, 512);
		if (nEntries > 0)
		{
			for (i = 0; i < nEntries; i++)
			{
				nStat = atEntries[i].wStat;
				wLayer = atEntries[i].wLayer;
				nValue = atEntries[i].nValue;
				ptStat = ItemStatCostGetRec(nStat);
				if (ptStat && ptStat->csvbits > 0)
				{
					if (ptStat->csvbits < 32)
					{
						if (ptStat->abFlags[ITEMSTATCOSTTXT_FLAG_csvsigned >> 3] & gdwBitMasks[ITEMSTATCOSTTXT_FLAG_csvsigned & 7])
						{
							if (nValue <= -1 << (ptStat->csvbits - 1) || nValue >= 1 << (ptStat->csvbits - 1))
								ErrorManagerLog("Save error: stat:%d  value:%d", nStat, nValue);
							nMax = (1 << (ptStat->csvbits - 1)) - 1;
							nMin = -1 << (ptStat->csvbits - 1);
							nValue = D2Min(D2Max(nValue, nMin), nMax);
						}
						else
						{
							if (nValue < 0 || nValue >= 1 << ptStat->csvbits)
								ErrorManagerLog("Save error: stat:%d  value:%d", nStat, nValue);
							nMax = (1 << ptStat->csvbits) - 1;
							nValue = D2Min(D2Max(nValue, 0), nMax);
						}
					}
					BitManipWrite(&tBits, nStat, 9);
					if (ptStat->csvparam)
					{
						if (wLayer >= 1 << ptStat->csvparam)
							ErrorManagerLog("Save error: stat:%d  param:%d", nStat, wLayer);
						BitManipWrite(&tBits, wLayer, ptStat->csvparam);
					}
					BitManipWrite(&tBits, nValue, ptStat->csvbits);
				}
			}
		}
	}
	BitManipWrite(&tBits, 511, 9);
	*ppbCur = pbCur + BitManipGetBytesUsed(&tBits);
	return 0;
}

int __fastcall PlrSave2WriteCorpses(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, BOOL fLeaving)
{
	SAVE2CORPSE tCorpse;
	BYTE *pbCur;
	UNIT *hCorpse;
	void *ptNode;
	WORD wCount;
	int nLength;

	pbCur = *ppbCur;
	hCorpse = NULL;
	wCount = 0;
	if (hPlayer->ptInventory == NULL)
		return 2;
	for (ptNode = INVENTORYGetTrackedListHead(hPlayer->ptInventory); ptNode; ptNode = INVENTORYNodeGetTrackedNext(ptNode))
	{
		hCorpse = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)(INVENTORYNodeGetTrackedKey(ptNode)));
		if (hCorpse && hCorpse->ptInventory && INVENTORYGetCategoryListCount(hCorpse->ptInventory) > 0)
		{
			wCount = 1;
			break;
		}
	}
	if (pbCur + 4 > pbEnd)
		return 1;
	*(WORD *)pbCur = SAVE2_TAG_CORPSES;
	pbCur += 2;
	*(WORD *)pbCur = wCount;
	pbCur += 2;
	if (hCorpse && wCount)
	{
		if (pbCur + sizeof(tCorpse) > pbEnd)
			return 1;
		tCorpse.nX = UnitReadX(hCorpse);
		tCorpse.nY = UnitReadY(hCorpse);
		*(SAVE2CORPSE *)pbCur = tCorpse;
		pbCur += sizeof(tCorpse);
		nLength = PlrSaveWriteItems(ptGame, hCorpse, pbCur, pbEnd - pbCur, FALSE, fLeaving);
		if (nLength >= 0)
			pbCur += nLength;
		else
			return 4;
	}
	*ppbCur = pbCur;
	return 0;
}

int __fastcall PlrSave2WriteGolem(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, BOOL fLeaving)
{
	BYTE *pbCur;
	BYTE *pbFlag;
	UNIT *hGolem;
	UNIT *hItem;
	void *ptNode;
	BOOL fItem;
	int nLength;

	pbCur = *ppbCur;
	fItem = FALSE;
	if (!ptGame->fExpansion)
		return 0;
	*(WORD *)pbCur = SAVE2_TAG_GOLEM;
	pbCur += 2;
	hGolem = PlayerPetsFind(ptGame, hPlayer, 3, TRUE);
	hItem = NULL;
	if (hGolem && UnitGetClass(hGolem) == IRON_GOLEM_CLASS && SkillsFindByKey(hPlayer, SKILL_IRONGOLEM, -1) && hGolem->ptInventory)
	{
		ptNode = INVENTORYGetCategoryListHead(hGolem->ptInventory);
		if (ptNode)
		{
			hItem = INVENTORYNodeGetKeyA(ptNode);
			if (hItem)
				fItem = TRUE;
		}
	}
	pbFlag = pbCur;
	*pbCur++ = (BYTE)fItem;
	if (fItem)
	{
		nLength = PlrSavePackItem(ptGame, hPlayer, hItem, pbCur, pbEnd - pbCur, FALSE, fLeaving);
		if (nLength <= 0)
			*pbFlag = 0;
		pbCur += nLength;
	}
	*ppbCur = pbCur;
	return 0;
}

static int PlrSave2WriteSkills(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline int PlrSave2WriteSkills(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	BYTE *pbCur;
	int nClass;
	int nSkill;
	int i;

	pbCur = *ppbCur;
	if (pbCur + (PlrSave2GetClassSkillCount() + 2) > pbEnd)
		return 1;
	*(WORD *)pbCur = SAVE2_TAG_SKILLS;
	pbCur += 2;
#line 766
	nClass = ClientGetClass(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__));
	if (nClass >= 7)
		return 2;
	for (i = 0; i < SkillsGetCountByClass(nClass); i++)
	{
		nSkill = SkillsGetFirstByClass(nClass, i);
		*pbCur++ = (BYTE)SkillsCalcNodeLevel(hPlayer, SkillsFindByKey(hPlayer, nSkill, -1), 0);
	}
	*ppbCur = pbCur;
	return 0;
}

static int PlrSave2WriteItems(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, BOOL fTrade, BOOL fLeaving);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline int PlrSave2WriteItems(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, BOOL fTrade, BOOL fLeaving)
{
	BYTE *pbCur;
	int nLength;

	pbCur = *ppbCur;
	nLength = PlrSaveWriteItems(ptGame, hPlayer, pbCur, pbEnd - pbCur, fTrade, fLeaving);
	if (nLength < 0)
		return 3;
	*ppbCur = pbCur + nLength;
	return 0;
}

static int PlrSave2WriteHirelingItems(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, BOOL fLeaving);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline int PlrSave2WriteHirelingItems(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, BOOL fLeaving)
{
	BYTE *pbCur;
	UNIT *hHireling;
	int nLength;

	pbCur = *ppbCur;
	*(WORD *)pbCur = SAVE2_TAG_HIRELING;
	pbCur += 2;
	hHireling = PlayerPetsFind(ptGame, hPlayer, 7, TRUE);
	if (hHireling)
	{
		nLength = PlrSaveWriteItems(ptGame, hHireling, pbCur, pbEnd - pbCur, FALSE, fLeaving);
		if (nLength >= 0)
			pbCur += nLength;
		else
			return 5;
	}
	*ppbCur = pbCur;
	return 0;
}

int __fastcall PlrSave2WriteCharacter(GAME *ptGame, UNIT *hPlayer, BYTE *pbBuffer, int *pnSize, int nMaxSize, BOOL fTrade, BOOL fLeaving)
{
	BYTE *pbCur;
	BYTE *pbEnd;
	int nSize;
	int nResult;

	pbCur = pbBuffer;
	pbEnd = pbBuffer + nMaxSize;
	*pnSize = 0;
	if (UnitGetType(hPlayer) != UNIT_PLAYER)
		nResult = 2;
	else if ((nResult = PlrSave2WriteHeader(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2WriteQuests(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2WriteWaypoints(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2WriteIntro(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2WriteStats(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2WriteSkills(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2WriteItems(ptGame, hPlayer, &pbCur, pbEnd, fTrade, fLeaving)) == 0
	 && (nResult = PlrSave2WriteCorpses(ptGame, hPlayer, &pbCur, pbEnd, fLeaving)) == 0
	 && (!ptGame->fExpansion
	 || ((nResult = PlrSave2WriteHirelingItems(ptGame, hPlayer, &pbCur, pbEnd, fLeaving)) == 0
	 && (nResult = PlrSave2WriteGolem(ptGame, hPlayer, &pbCur, pbEnd, fLeaving)) == 0)))
	{
		nSize = pbCur - pbBuffer;
		*pnSize = nSize;
		((SAVE2HEADER *)pbBuffer)->dwSize = nSize;
		((SAVE2HEADER *)pbBuffer)->dwChecksum = BitManipChecksum(pbBuffer, nSize);
		return 0;
	}
	*pnSize = 0;
	return nResult;
}

int __fastcall PlrSave2CheckFlags(GAME *ptGame, WORD wFlags)
{
	int nProgress;

	if (wFlags & 32)
	{
		if (!ptGame->fExpansion)
			return 8;
	}
	else if (ptGame->fExpansion)
		return 9;
	if (wFlags & 64)
	{
		if (!ptGame->fLadder)
			return 25;
	}
	else if (ptGame->fLadder)
		return 26;
	if (wFlags & 4)
	{
		if (wFlags & 8)
			return 10;
		if (!(ArenaGetFlags(ptGame) & 2048))
			return 11;
	}
	else if (ArenaGetFlags(ptGame) & 2048)
		return 12;
	nProgress = (wFlags >> 8) & 31;
	if (ptGame->bDifficultyLevel > 1)
	{
		if (((wFlags & 32) && nProgress < 10) || nProgress < 8)
			return 14;
	}
	else if (ptGame->bDifficultyLevel > 0)
	{
		if (((wFlags & 32) && nProgress < 5) || nProgress < 4)
			return 13;
	}
	return 0;
}

static __inline void PlrSave2UnpackKey(const WORD *pwKey, int *pnSkill, DWORD *pdwHand, DWORD *pdwItemIdx)
{
	if (pwKey[0] == 65535)
	{
		*pnSkill = -1;
		*pdwHand = 0;
		*pdwItemIdx = -1;
		return;
	}
	*pnSkill = pwKey[0] & 4095;
	*pdwHand = pwKey[0] >> 15;
	*pdwItemIdx = pwKey[1];
	if (!*pdwItemIdx)
		*pdwItemIdx = -1;
}

extern void PlrSave2AttachUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient);
__inline void PlrSave2AttachUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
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

static __inline BYTE PlrSave2TownAct(BYTE bTown)
{
	bTown &= 127;
	if (bTown >= 5)
		bTown = 0;
	return bTown;
}

int __fastcall PlrSave2ReadHeader(GAME *ptGame, CLIENT *hClient, BYTE **ppbCur, BYTE *pbEnd, UNIT **phPlayer)
{
	SAVE2HEADER *ptHeader;
	PLRINFO *ptPlrInfo;
	BYTE *pbNext;
	char *pszName;
	DWORD dwChecksum;
	DWORD dwTown;
	DWORD dwHand;
	int nSkill;
	int nSize;
	int nResult;
	int nClass;
	DWORD dwItemIdx;
	BYTE bTown;
	int i;

	ptHeader = (SAVE2HEADER *)*ppbCur;
	*phPlayer = NULL;
	ClientSetFlags(hClient, 0);
	pbNext = (BYTE *)ptHeader + sizeof(SAVE2HEADER);
	if (pbNext > pbEnd)
		return 4;
	nSize = pbEnd - (BYTE *)ptHeader;
	dwChecksum = ptHeader->dwChecksum;
	ptHeader->dwChecksum = 0;
	if (BitManipChecksum((const BYTE *)ptHeader, nSize) != dwChecksum)
		return 6;
	if (nSize != ptHeader->dwSize)
		return 5;
	if (ptHeader->dwVersion <= 91 || ptHeader->dwVersion > SAVE2_VERSION)
		return 7;
	ptHeader->szName[15] = 0;
	pszName = ClientGetName(hClient);
	if (pszName == NULL)
		return 3;
	if (_stricmp(pszName, ptHeader->szName))
		return 7;
	nResult = PlrSave2CheckFlags(ptGame, (WORD)ptHeader->dwFlags);
	if (nResult)
		return nResult;
	if (ptHeader->bClass > 7)
		return 4;
	nClass = ptHeader->bClass;
	ClientSetClass(hClient, nClass);
	if (ptHeader->dwFlags & 1)
	{
		ptHeader->dwFlags &= ~1;
		ClientSetFlags(hClient, (WORD)ptHeader->dwFlags);
		*ppbCur = pbNext;
		return 2;
	}
	ClientsSetWeaponSwitch(hClient, ptHeader->dwWeaponSwitch & 1);
	ClientSetFlags(hClient, (WORD)ptHeader->dwFlags);
	ClientSetSaveField2c(hClient, ptHeader->dwCreateTime);
	bTown = ptHeader->abTown[ptGame->bDifficultyLevel];
	dwTown = bTown & 128;
	ClientSetAct(hClient, PlrSave2TownAct(bTown));
	if (ptGame->bGameType == 3 && !ptGame->dwSeedFixed && dwTown)
		ptGame->dwSeed = ptHeader->dwSeed;
	*phPlayer = SUnitCreate(UNIT_PLAYER, nClass, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSave2AttachUnit(ptGame, *phPlayer, hClient);
	SUnitMsgSendUnit(ClientGetGame(hClient), *phPlayer, hClient);
	for (i = 0; i < 16; i++)
	{
		PlrSave2UnpackKey(ptHeader->awHotkeys[i], &nSkill, &dwHand, &dwItemIdx);
		ClientSetPair(hClient, i, nSkill, dwHand, dwItemIdx);
	}
	ptPlrInfo = UnitGetPlrInfo(*phPlayer);
	if (ptPlrInfo == NULL)
		return 4;
	PlrSave2UnpackKey(&ptHeader->wLeftSkill, &nSkill, &dwHand, &dwItemIdx);
	ptPlrInfo->dwLeftSkillId = nSkill;
	ptPlrInfo->dwLeftItemIdx = dwItemIdx;
	PlrSave2UnpackKey(&ptHeader->wRightSkill, &nSkill, &dwHand, &dwItemIdx);
	ptPlrInfo->dwRightSkillId = nSkill;
	ptPlrInfo->dwRightItemIdx = dwItemIdx;
	PlrSave2UnpackKey(&ptHeader->wSwapLeftSkill, &nSkill, &dwHand, &dwItemIdx);
	ptPlrInfo->dwSwapLeftSkillId = nSkill;
	ptPlrInfo->dwSwapLeftItemIdx = dwItemIdx;
	PlrSave2UnpackKey(&ptHeader->wSwapRightSkill, &nSkill, &dwHand, &dwItemIdx);
	ptPlrInfo->dwSwapRightSkillId = nSkill;
	ptPlrInfo->dwSwapRightItemIdx = dwItemIdx;
	ClientSetGuildEmblem(hClient, ptHeader->bGuildEmblem, 0, 0);
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2ReadWaypoints(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	SAVE2WAYPOINTS *ptWaypoints;
	PLRINFO *ptPlrInfo;
	BYTE *pbNext;
	WORD wTag;
	int i;

	ptWaypoints = (SAVE2WAYPOINTS *)*ppbCur;
	pbNext = (BYTE *)ptWaypoints + sizeof(SAVE2WAYPOINTS);
	if (pbNext > pbEnd)
		return 16;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptWaypoints->wTag != 21335)
		return 16;
	for (i = 0; i < 3; i++)
	{
		wTag = ptWaypoints->awWaypoints[i][0];
		if (wTag != 258 && wTag != 257 && wTag != 0)
			return 16;
		WaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], ptWaypoints->awWaypoints[i]);
	}
	*ppbCur = pbNext;
	return 0;
}

static int PlrSave2ReadIntro(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline int PlrSave2ReadIntro(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	SAVE2INTRO *ptIntro;
	PLRINFO *ptPlrInfo;
	BYTE *pbCur;
	BYTE *pbNext;
	int i;

	pbCur = *ppbCur;
	pbNext = pbCur + sizeof(SAVE2INTRO);
	if (pbNext > pbEnd)
		return 17;
	ptIntro = (SAVE2INTRO *)pbCur;
	if (ptIntro->wTag != 30465)
		return 17;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	for (i = 0; i < 3; i++)
	{
		PlrIntroSetMetBits(ptPlrInfo->ptIntro[i], ptIntro->adwMet[i]);
		PlrIntroSetIntroducedBits(ptPlrInfo->ptIntro[i], ptIntro->adwIntroduced[i]);
	}
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2ReadStatBits(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	BITBUFFER tBits;
	ITEMSTATCOSTTXT *ptStat;
	BYTE *pbCur;
	int nStat;
	int nLayer;
	int nValue;

	pbCur = *ppbCur + 2;
	if (pbCur > pbEnd)
		return 18;
	if (*(WORD *)*ppbCur != SAVE2_TAG_STATS)
		return 18;
	BitManipInitBuffer(&tBits, pbCur, pbEnd - pbCur);
	for (nStat = BitManipReadUnsigned(&tBits, 9); nStat < 511; nStat = BitManipReadUnsigned(&tBits, 9))
	{
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat == NULL || ptStat->csvbits <= 0)
		{
			ErrorManagerLog("WARNING: sPLAYERSAVEReadStatsEx, Attempt to set an invalid stat!\n");
			return 18;
		}
		nLayer = 0;
		if (ptStat->csvparam > 0)
			nLayer = BitManipReadSigned(&tBits, ptStat->csvparam);
		if (ptStat->csvbits < 32 && (ptStat->abFlags[ITEMSTATCOSTTXT_FLAG_csvsigned >> 3] & gdwBitMasks[ITEMSTATCOSTTXT_FLAG_csvsigned & 7]))
			nValue = BitManipReadSigned(&tBits, ptStat->csvbits);
		else
			nValue = BitManipReadUnsigned(&tBits, ptStat->csvbits);
		StatsUnitSetValue(hPlayer, nStat, nValue, nLayer);
	}
	*ppbCur = pbCur + BitManipGetBytesUsed(&tBits);
	return 0;
}

int __fastcall PlrSave2ReadStats(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int nStats)
{
	BYTE *pbCur;
	BYTE *pbBits;
	int *pnValue;
	WORD wTag;
	int nBytes;
	int nCount;
	int nRead;
	int i;

	if (dwVersion > SAVE2_VERSION_OLDSTATS)
		return PlrSave2ReadStatBits(ptGame, hPlayer, ppbCur, pbEnd, dwVersion);
	nBytes = (nStats + 7) / 8;
	pbCur = *ppbCur;
	if (pbCur + nBytes + 2 > pbEnd)
		return 18;
	wTag = *(WORD *)pbCur;
	pbCur += 2;
	if (wTag != SAVE2_TAG_STATS)
		return 18;
	pbBits = pbCur;
	pbCur += nBytes;
	nCount = BitManipCountBits(pbBits, nBytes);
	if (pbCur + nCount * sizeof(int) > pbEnd)
		return 18;
	nRead = 0;
	pnValue = (int *)pbCur;
	for (i = 0; i < nStats; i++)
	{
		if (pbBits[i >> 3] & gdwBitMasks[i & 7])
		{
			StatsUnitSetValue(hPlayer, i, pnValue[nRead++], 0);
		}
		else
			StatsUnitSetValue(hPlayer, i, 0, 0);
	}
	*ppbCur = pbCur + nRead * sizeof(int);
	return 0;
}

__inline void __fastcall PlrSave2SetSkill(GAME *ptGame, UNIT *hPlayer, int nSkill, BYTE bLevel)
{
	if (bLevel)
		SkillsSetLevel(hPlayer, nSkill, bLevel, TRUE);
}

int __fastcall PlrSave2ReadSkills(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int nSkills)
{
	BYTE *pbSkills;
	CLIENT *hClient;
	int nClass;
	int nSkill;
	WORD wTag;
	BYTE bLevel;
	int i;

	pbSkills = *ppbCur;
	if (pbSkills + 2 > pbEnd)
		return 19;
	wTag = *(WORD *)pbSkills;
	pbSkills += 2;
	if (wTag != SAVE2_TAG_SKILLS)
		return 19;
#line 1611
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (hClient == NULL)
		return 19;
	nClass = ClientGetClass(hClient);
	for (i = 0; i < nSkills; i++)
	{
		nSkill = SkillsGetFirstByClass(nClass, i);
		if (i > SkillsGetCountByClass(nClass))
			break;
		bLevel = pbSkills[i];
		PlrSave2SetSkill(ptGame, hPlayer, nSkill, bLevel);
	}
	SCmdSendSkillList(hClient, hPlayer);
	SkillsRefreshUnit(hPlayer);
	*ppbCur = pbSkills + nSkills;
	return 0;
}

extern int PlrSave2ReadItems(GAME *ptGame, UNIT *hUnit, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int *pnError);
__inline int PlrSave2ReadItems(GAME *ptGame, UNIT *hUnit, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int *pnError)
{
	BYTE *pbCur;
	int nResult;
	int nRead;

	pbCur = *ppbCur;
	nRead = 0;
	nResult = PlrSaveReadItems(ptGame, hUnit, pbCur, dwVersion, pbEnd - pbCur, FALSE, &nRead);
	if (nResult)
	{
		if (pnError)
			*pnError = nResult;
		return 20;
	}
	*ppbCur = pbCur + nRead;
	return 0;
}

int __fastcall PlrSave2ReadCorpses(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int *pnError)
{
	CLIENT *hClient;
	UNIT *hCorpse;
	BYTE *pbCur;
	WORD wCount;
	int nCount;
	int nItemError;
	int i;

	pbCur = *ppbCur;
#line 1681
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (hClient == NULL)
	{
		if (pnError)
			*pnError = 101;
		return 21;
	}
	if (pbCur + 4 > pbEnd)
	{
		if (pnError)
			*pnError = 102;
		return 21;
	}
	if (*(WORD *)pbCur != SAVE2_TAG_CORPSES)
	{
		if (pnError)
			*pnError = 103;
		return 21;
	}
	pbCur += 2;
	wCount = *(WORD *)pbCur;
	pbCur += 2;
	if (wCount > 1)
	{
		if (pnError)
			*pnError = 104;
		return 21;
	}
	for (i = 0, nCount = wCount; i < nCount; i++)
	{
		pbCur += 12;
		if (pbCur > pbEnd)
		{
			if (pnError)
				*pnError = 105;
			return 21;
		}
		hCorpse = SUnitCreate(UNIT_PLAYER, UnitGetClass(hPlayer), 0, 0, ptGame, NULL, 1, 17, 0);
		if (hCorpse == NULL)
		{
			if (pnError)
				*pnError = 106;
			return 21;
		}
		hCorpse->dwFlags0 &= ~4;
		SUnitSetClient(hCorpse, hClient);
		UnitSetPlayerName(hCorpse, ClientGetName(hClient));
		SUnitInitSeed(hCorpse, &ptGame->tSeed);
		StatsUnitSetActiveStateBit(hCorpse, STATE_PLAYERBODY, 1);
		hCorpse->dwFlags0 &= ~16;
		INVENTORYSetOwnerId(hCorpse->ptInventory, UnitGetId(hPlayer));
		nItemError = 0;
		if (PlrSave2ReadItems(ptGame, hCorpse, &pbCur, pbEnd, dwVersion, &nItemError))
		{
			if (pnError)
				*pnError = nItemError;
			return 21;
		}
		INVENTORYAppendTrackedNode(hPlayer->ptInventory, UnitGetId(hCorpse), 0, 1);
		SCmdSendAllCorpse(ptGame, UnitGetId(hPlayer), UnitGetId(hCorpse), 1);
	}
	*ppbCur = pbCur;
	return 0;
}

UNIT *__fastcall PlrSave2RestoreHireling(GAME *ptGame, UNIT *hPlayer, SAVE2HIRE *ptHire, DWORD dwVersion)
{
	int nMaxLevel;
	HIRELINGTXT *ptMercStats;
	SAVE2HIRE tHire;
	PETDATA tData;
	UNIT *hHireling;
	DWORD dwExperience;
	DWORD dwDead;
	int nLevel;
	int nNext;

	if (!ptHire->dwExperience && !ptHire->dwSeed && !ptHire->wName)
		return NULL;
	tHire = *ptHire;
	ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, tHire.wHireId, 1);
	if (ptMercStats == NULL)
		return NULL;
	tHire.wName += ptMercStats->wNameFirst;
	if (tHire.wName > ptMercStats->wNameLast)
		tHire.wName = ptMercStats->wNameFirst;
	dwDead = tHire.dwFlags & 65536;
	hHireling = SUnitNpcRestoreHire(ptGame, hPlayer, tHire.wName, tHire.dwSeed, tHire.wHireId, ptMercStats->Class, dwDead);
	if (hHireling == NULL)
		return NULL;
	tData.dwSeed = tHire.dwSeed;
	tData.dwHireId = tHire.wName;
	tData.dwField08New = tHire.wHireId;
	PlayerPetsSetData(hPlayer, 7, UnitGetId(hHireling), &tData);
	StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	nMaxLevel = DataTblsGetMaxLevel(0);
	dwExperience = tHire.dwExperience;
	nLevel = 1;
	if ((DWORD)StatsUnitGetValue(hHireling, STATS_EXPERIENCE, 0) < dwExperience)
		StatsUnitSetValue(hHireling, STATS_EXPERIENCE, dwExperience, 0);
	SUnitMsgUnitStat(hHireling, STATS_EXPERIENCE, dwExperience);
	while (1)
	{
		ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, tHire.wHireId, nLevel);
		if (ptMercStats == NULL)
		{
			SUnitFree(ptGame, hHireling);
			return NULL;
		}
		nNext = nLevel + 1;
		if (nNext > nMaxLevel || dwExperience < (DWORD)MonsterKillsLogCalcExperience(nNext, ptMercStats->exp_lvl))
			break;
		nLevel = nNext;
	}
	MonsterAIHirelingLevelUp(ptGame, hPlayer, hHireling, nLevel);
	if (dwDead)
	{
		PlayerPetsRemoveUnit(ptGame, hPlayer, hHireling);
		hHireling->dwFlags0 |= 65536;
		SUnitSetMode(ptGame, hHireling, 12);
		MonsterRemoveEvents(ptGame, hHireling);
	}
	if (hHireling->ptInventory == NULL)
		INVENTORYCreate(NULL, hHireling);
	return hHireling;
}

int __fastcall PlrSave2ReadHirelingItems(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int *pnError)
{
	BYTE *pbCur;
	BYTE *pbItems;
	int nItemError;

	pbCur = *ppbCur;
	if (!ptGame->fExpansion)
		return 0;
	pbItems = pbCur + 2;
	if (pbItems > pbEnd)
		return 0;
	if (*(WORD *)pbCur != SAVE2_TAG_HIRELING)
	{
		if (pnError)
			*pnError = 101;
		return 22;
	}
	if (hHireling)
	{
		nItemError = 0;
		if (PlrSave2ReadItems(ptGame, hHireling, &pbItems, pbEnd, dwVersion, &nItemError))
		{
			if (pnError)
				*pnError = nItemError;
			return 22;
		}
		ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
		ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
		if (!SUnitIsDead(hHireling))
			StatsUnitSetValue(hHireling, STATS_HITPOINTS, StatsUnitCalcMaxHp(hHireling), 0);
	}
	*ppbCur = pbItems;
	return 0;
}

BOOL __fastcall PlrSave2CreateGolemItem(GAME *ptGame, UNIT *hPlayer, UNIT **phItem, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	ITEMBRIEF tBrief;
	BYTE *pbCur;
	UNIT *hItem;
	UNIT *hParent;
	int nSize;
	int nSockets;
	int nResult;
	int j;

	pbCur = *ppbCur;
	*phItem = NULL;
	nSize = pbEnd - pbCur;
	ITEMSUnpackBrief(pbCur, nSize, TRUE, &tBrief);
	if (tBrief.dwClassId == -1)
		return FALSE;
	hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbCur, nSize, TRUE, &tBrief, &nSize, dwVersion);
	if (hItem == NULL)
		return FALSE;
	pbCur += nSize;
	INVENTORYModeOnItemLoaded(hItem);
	hParent = hItem;
	nSockets = tBrief.nSockets;
	for (j = 0; j < nSockets; j++)
	{
		nSize = pbEnd - pbCur;
		ITEMSUnpackBrief(pbCur, nSize, TRUE, &tBrief);
		hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbCur, nSize, TRUE, &tBrief, &nSize, dwVersion);
		if (hItem == NULL)
		{
			SUnitFree(ptGame, hParent);
			return FALSE;
		}
		pbCur += nSize;
		INVENTORYModeOnItemLoaded(hItem);
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		if (!ITEMSModeSocketGem(ptGame, hPlayer, UnitGetId(hItem), UnitGetId(hParent), &nResult, FALSE, TRUE, FALSE))
		{
			SUnitFree(ptGame, hParent);
			return FALSE;
		}
	}
	if ((ITEMSDataGetFlags(hParent) & 67108864) && !ITEMSGetRuneWord(hParent))
	{
		ITEMSModeDeleteItem(ptGame, hPlayer, hParent);
		hParent = NULL;
	}
	*ppbCur = pbCur;
	*phItem = hParent;
	return TRUE;
}

int __fastcall PlrSave2ReadGolem(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	BYTE *pbCur;
	UNIT *hItem;
	void *hSkill;
	BYTE bGolem;

	pbCur = *ppbCur;
	if (!ptGame->fExpansion)
		return 0;
	if (pbCur + 2 > pbEnd)
		return 0;
	if (*(WORD *)pbCur != SAVE2_TAG_GOLEM)
		return 23;
	pbCur += 2;
	bGolem = *pbCur++;
	if (bGolem)
	{
		hItem = NULL;
		hSkill = SkillsFindByKeyAnyItem(hPlayer, SKILL_IRONGOLEM);
		if (hSkill == NULL)
			return 23;
		UnitSetSkillThirdCached(hPlayer, hSkill);
		if (!PlrSave2CreateGolemItem(ptGame, hPlayer, &hItem, &pbCur, pbEnd, dwVersion))
			return 23;
		UnitSetMode(hItem, ITEMMODE_ONGROUND);
#line 2023
		ClientSetField42c(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), UnitGetId(hItem));
	}
	*ppbCur = pbCur;
	return 0;
}

static DWORD PlrSave2GetItemId(GAME *ptGame, UNIT *hPlayer, DWORD dwIdx);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline DWORD PlrSave2GetItemId(GAME *ptGame, UNIT *hPlayer, DWORD dwIdx)
{
	void *ptNode;
	UNIT *hItem;
	DWORD dwCur;

	if (hPlayer->ptInventory == NULL)
		return -1;
	dwCur = 1;
	ptNode = INVENTORYGetCategoryListHead(hPlayer->ptInventory);
	while (ptNode)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (dwCur == dwIdx)
			return UnitGetId(hItem);
		dwCur++;
	}
	return -1;
}

void __fastcall PlrSave2FinishLoad(GAME *ptGame, UNIT *hPlayer, int nLife, int nMana)
{
	PLRINFO *ptPlrInfo;
	CLIENT *hClient;
	DWORD dwNextLevel;
	int nValue;
	int nClass;
	int nLevel;
	int i;

#line 2060
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	nValue = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
	if (nValue < 0 || nValue > UnitCalcGoldLimit(hPlayer))
		UnitStatSet(hPlayer, STATS_GOLD, 0);
	nValue = StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0);
	if (nValue < 0 || nValue > UnitCalcGoldBankLimit(hPlayer))
		UnitStatSet(hPlayer, STATS_GOLDBANK, 0);
	nValue = StatsUnitCalcMaxStamina(hPlayer);
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nValue, 0);
	for (i = 0; i < 16; i++)
	{
		DWORD dwItemId;
		DWORD dwHand;
		int nSkill;

		ClientGetPair(hClient, i, &nSkill, &dwHand, &dwItemId);
		if (dwItemId)
		{
			dwItemId = PlrSave2GetItemId(ptGame, hPlayer, dwItemId);
			ClientSetPair(hClient, i, nSkill, dwHand, dwItemId);
		}
	}
	if (ptPlrInfo->dwLeftItemIdx)
		ptPlrInfo->dwLeftItemIdx = PlrSave2GetItemId(ptGame, hPlayer, ptPlrInfo->dwLeftItemIdx);
	if (ptPlrInfo->dwRightItemIdx)
		ptPlrInfo->dwRightItemIdx = PlrSave2GetItemId(ptGame, hPlayer, ptPlrInfo->dwRightItemIdx);
	if (ptPlrInfo->dwSwapLeftItemIdx)
		ptPlrInfo->dwSwapLeftItemIdx = PlrSave2GetItemId(ptGame, hPlayer, ptPlrInfo->dwSwapLeftItemIdx);
	if (ptPlrInfo->dwSwapRightItemIdx)
		ptPlrInfo->dwSwapRightItemIdx = PlrSave2GetItemId(ptGame, hPlayer, ptPlrInfo->dwSwapRightItemIdx);
	if (ptPlrInfo->dwLeftSkillId)
		SkillsSetCurrent(hPlayer, TRUE, ptPlrInfo->dwLeftSkillId, ptPlrInfo->dwLeftItemIdx);
	if (ptPlrInfo->dwRightSkillId)
		SkillsSetCurrent(hPlayer, FALSE, ptPlrInfo->dwRightSkillId, ptPlrInfo->dwRightItemIdx);
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nLife, 0);
	StatsUnitSetValue(hPlayer, STATS_MANA, nMana, 0);
	StatsUnitSetValue(hPlayer, STATS_ATTACKRATE, 100, 0);
	StatsUnitSetValue(hPlayer, STATS_VELOCITYPERCENT, 100, 0);
	StatsUnitSetValue(hPlayer, STATS_OTHER_ANIMRATE, 100, 0);
	nClass = UnitGetClass(hPlayer);
	nLevel = StatsUnitGetBaseValue(hPlayer, STATS_LEVEL, 0);
	dwNextLevel = DataTblsGetExperience(nClass, nLevel);
	StatsUnitSetValue(hPlayer, STATS_NEXTEXP, dwNextLevel, 0);
	if (ClientsGetWeaponSwitch(hClient))
		SCmdSendWeaponSwitch(hClient);
}

static __inline int PlrSave2NewCharacter(GAME *ptGame, CLIENT *hClient, UNIT **phPlayer)
{
	PLRINFO *ptPlrInfo;
	CHARSTATSTXT *ptRec;
	void *hSkill;
	UNIT *hPlayer;
	DWORD dwClass;
	BYTE bAct;

	GameLog(6, "[CLIENT]  PlayerCreate: %s", ClientGetName(hClient));
	ClientMarkNew(hClient);
	dwClass = ClientGetClass(hClient);
	hPlayer = SUnitCreate(UNIT_PLAYER, dwClass, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSave2AttachUnit(ptGame, hPlayer, hClient);
	GuildsClientCreated(hClient, 0, TRUE);
	SUnitMsgSendUnit(ptGame, hPlayer, hClient);
	bAct = ClientGetAct(hClient);
	PlrEvalInit(ptGame, hPlayer, bAct);
	PlayerAddStartItems(hPlayer, ptGame, bAct);
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	ptPlrInfo->dwLeftSkillId = 0;
	ptPlrInfo->dwRightSkillId = 0;
	if (!bAct)
	{
		ptRec = CharStatsGetRec(UnitGetClass(hPlayer));
		if (ptRec && ptRec->StartSkill)
		{
			hSkill = SkillsFindByKeyAnyItem(hPlayer, ptRec->StartSkill);
			if (hSkill)
			{
				SkillsSetCurrent(hPlayer, FALSE, ptRec->StartSkill, -1);
				ptPlrInfo->dwRightSkillId = ptRec->StartSkill;
			}
		}
	}
	QuestsPlayerStarted(ptGame, hPlayer, TRUE);
	*phPlayer = hPlayer;
	return 0;
}

static const int sganPlrSave2Errors[27] = { 0, 14, 9, 14, 9, 14, 14, 1, 24, 23, 21, 20, 19, 17, 18, 2, 3, 11, 4, 5, 7, 8, 10, 10, 14, 26, 25 };

static __inline int PlrSave2ReadQuests(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	SAVE2QUESTS *ptQuests;
	PLRINFO *ptPlrInfo;
	BYTE *pbCur;
	BYTE *pbNext;
	int i;

	pbCur = *ppbCur;
	pbNext = pbCur + sizeof(SAVE2QUESTS);
	if (pbNext > pbEnd)
		return 15;
	ptQuests = (SAVE2QUESTS *)pbCur;
	if (ptQuests->dwTag != 560951127)
		return 15;
	if (ptQuests->dwField04 != 6)
		return 15;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	for (i = 0; i < 3; i++)
		QuestRecordCopyAndSweep(ptPlrInfo->apQuestRecords[i], ptQuests->abQuests[i], 96, 1);
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2LoadCharacter(GAME *ptGame, CLIENT *hClient, BYTE *pbData, int nSize, UNIT **phPlayer, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	UNIT *hPlayer;
	UNIT *hHireling;
	BYTE *pbCur;
	BYTE *pbEnd;
	DWORD dwVersion;
	BOOL fLoaded;
	int nResult;
	int nItemError;
	int nLife;
	int nMana;

	pbCur = pbData;
	pbEnd = pbData + nSize;
	hPlayer = NULL;
	*phPlayer = NULL;
	fLoaded = FALSE;
	if (hClient == NULL)
	{
		nResult = 3;
		goto lbFailed;
	}
	nResult = PlrSave2ReadHeader(ptGame, hClient, &pbCur, pbEnd, phPlayer);
	if (nResult)
	{
		if (nResult == 2 && pbCur == pbEnd)
			return PlrSave2NewCharacter(ptGame, hClient, phPlayer);
		goto lbFailed;
	}
	hPlayer = *phPlayer;
	dwVersion = ((SAVE2HEADER *)pbData)->dwVersion;
	if ((nResult = PlrSave2ReadQuests(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2ReadWaypoints(ptGame, hPlayer, &pbCur, pbEnd, dwVersion)) == 0
	 && (nResult = PlrSave2ReadIntro(ptGame, hPlayer, &pbCur, pbEnd)) == 0
	 && (nResult = PlrSave2ReadStats(ptGame, hPlayer, &pbCur, pbEnd, dwVersion, ((SAVE2HEADER *)pbData)->bStats)) == 0)
	{
		nLife = StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0);
		nMana = StatsUnitGetValue(hPlayer, STATS_MANA, 0);
		if ((nResult = PlrSave2ReadSkills(ptGame, hPlayer, &pbCur, pbEnd, dwVersion, ((SAVE2HEADER *)pbData)->bSkills)) == 0
		 && (nResult = PlrSave2ReadItems(ptGame, hPlayer, &pbCur, pbEnd, dwVersion, NULL)) == 0
		 && (nResult = PlrSave2ReadCorpses(ptGame, hPlayer, &pbCur, pbEnd, dwVersion, &nItemError)) == 0)
		{
			hHireling = PlrSave2RestoreHireling(ptGame, hPlayer, &((SAVE2HEADER *)pbData)->tHire, dwVersion);
			nResult = PlrSave2ReadHirelingItems(ptGame, hPlayer, hHireling, &pbCur, pbEnd, dwVersion, &nItemError);
			if (!nResult)
			{
				if (hHireling)
					MonsterAIHirelingSendStats(ptGame, hPlayer, 1);
				nResult = PlrSave2ReadGolem(ptGame, hPlayer, &pbCur, pbEnd, dwVersion);
				if (!nResult)
					fLoaded = TRUE;
			}
		}
	}
lbFailed:
	if (!fLoaded)
	{
		if (nResult < 0 || nResult >= 27)
			nResult = 1;
		if (hPlayer)
		{
			if (UnitGetPathRoom(hPlayer))
				DungeonRoomAddNode(UnitGetPathRoom(hPlayer), UnitGetType(hPlayer), UnitGetId(hPlayer));
			SUnitFree(ptGame, hPlayer);
		}
		ClientSetPlayerUnit(hClient, NULL);
		return sganPlrSave2Errors[nResult];
	}
	PlrSave2FinishLoad(ptGame, hPlayer, nLife, nMana);
	return 0;
}
