#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <limits.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\D2Game\\PLAYER\\PlrSave2.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "PlayerPets.h"
#include "PlrSave.h"
#include "../ITEMS/ItemMode.h"
#include "../QUESTS/a2q3.h"
#include "../GAME/SCmd.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/SUNITNPC.h"
#include "../MONSTER/Monster.h"
#include "../GUILDS/Guilds.h"
#include "Player.h"
#include "../QUESTS/QUESTS.h"
#include "FogImports.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define SAVE2_MAGIC			0xAA55AA55
#define SAVE2_VERSION		92
#define SAVE2_TAG_STATS		26215
#define SAVE2_TAG_SKILLS	26217
#define SAVE2_TAG_HIRELING	26218
#define SAVE2_TAG_GOLEM		26219
#define SAVE2_TAG_CORPSES	19786
#define HOTKEY_LEFT_FLAG	32768
#define IRON_GOLEM_CLASS	291

#pragma pack(push, 1)
struct SAVE2HIRE
{
 	DWORD		dwFlags;
 	DWORD		dwSeed;
 	WORD		wName;
 	WORD		wHireId;
 	DWORD		dwExperience;
};
struct SAVE2HEADER
{
 	DWORD		dwMagic;
 	DWORD		dwVersion;
 	DWORD		dwSize;
 	DWORD		dwChecksum;
 	DWORD		dwWeaponSwitch;
 	char		szName[16];
 	DWORD		dwFlags;
 	BYTE		bClass;
 	BYTE		bStats;
 	BYTE		bSkills;
 	BYTE		bLevel;
 	DWORD		dwCreateTime;
 	DWORD		dwSaveTime;
 	DWORD		dwField34;
 	WORD		awHotkeys[16][2];
 	WORD		wLeftSkill;
 	WORD		wLeftItem;
 	WORD		wRightSkill;
 	WORD		wRightItem;
 	WORD		wSwapLeftSkill;
 	WORD		wSwapLeftItem;
 	WORD		wSwapRightSkill;
 	WORD		wSwapRightItem;
 	BYTE		abComponentGfx[16];
 	BYTE		abComponentColors[16];
 	BYTE		abTown[3];
 	DWORD		dwSeed;
 	SAVE2HIRE	tHire;
 	BYTE		abUnused[144];
};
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
 	BYTE		abWaypoints[3][24];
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
typedef struct SAVE2HEADER SAVE2HEADER;
typedef struct SAVE2QUESTS SAVE2QUESTS;
typedef struct SAVE2WAYPOINTS SAVE2WAYPOINTS;
typedef struct SAVE2INTRO SAVE2INTRO;
typedef struct SAVE2CORPSE SAVE2CORPSE;
typedef struct SAVE2HIRE SAVE2HIRE;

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

void __fastcall PlayerPetsSetData(UNIT *hPlayer, int eType, DWORD dwUnitId, PETDATA *ptData);
void __fastcall PlayerPetsRemoveUnit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);
void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue);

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

DWORD __fastcall ClientGetClass(CLIENT *ptClient);
void __fastcall ClientSetClass(CLIENT *ptClient, DWORD dwClass);
void __fastcall ClientSetFlags(CLIENT *ptClient, WORD wFlags);
void __fastcall ClientSetPlayerUnit(CLIENT *ptClient, UNIT *hUnit);
void __fastcall ClientsSetWeaponSwitch(CLIENT *ptClient, BYTE bSwitch);
void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, int *pnSkillId, DWORD *pdwHand, DWORD *pdwItemId);
BYTE __fastcall ClientsGetWeaponSwitch(CLIENT *ptClient);
void __fastcall SCmdSendWeaponSwitch(CLIENT *ptClient);
void __fastcall ClientMarkNew(CLIENT *ptClient);
void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct);
void __fastcall PlrIntroSetMetBits(PLRINTRO *ptIntro, const DWORD *pdwBits);
void __fastcall PlrIntroSetIntroducedBits(PLRINTRO *ptIntro, const DWORD *pdwBits);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall PlrIntroGetMetBits(PLRINTRO *ptIntro, DWORD *pdwBits);
void __fastcall PlrIntroGetIntroducedBits(PLRINTRO *ptIntro, DWORD *pdwBits);
int __fastcall PlrSavePackItem(GAME *ptGame, UNIT *hItem, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving);

static const int sganSkillFirst[7] = { 6, 36, 66, 96, 126, 221, 251 };
static const int sganSkillCount[7] = { 30, 30, 30, 30, 30, 30, 30 };

#define UnitGetStats(hUnit)	((hUnit)->hStats)

extern WORD PlrSave2GetItemIndex(UNIT *hPlayer, DWORD dwItemId); __inline WORD PlrSave2GetItemIndex(UNIT *hPlayer, DWORD dwItemId)
{
	void *ptNode;
	UNIT *hItem;
	int nIdx;

	if (dwItemId == -1)
		return 0;
	if (!hPlayer->ptInventory)
		return 0;
	nIdx = 1;
	ptNode = D2CommonINVENTORYGetCategoryListHead(hPlayer->ptInventory);
	while (ptNode)
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (hItem->dwId == dwItemId)
		{
#line 247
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
	if (!hHireling)
		return;
	ptData = PlayerPetsGetData(hPlayer, hHireling->dwId);
	ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(ptData->dwField08New, D2CommonStatsUnitGetValue(hHireling, 12));
	if (!ptMercStats)
		return;
	ptHeader->tHire.dwSeed = ptData->dwSeed;
	ptHeader->tHire.wName = (WORD)ptData->dwHireId;
	ptHeader->tHire.wHireId = (WORD)ptData->dwField08New;
	ptHeader->tHire.dwExperience = D2CommonStatsUnitGetValue(hHireling, 13);
	ptHeader->tHire.dwFlags = 0;
	ptHeader->tHire.wName -= ptMercStats->wNameFirst;
	if (SUnitIsDead(hHireling))
		ptHeader->tHire.dwFlags |= 65536;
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
	int nSkillId;
	DWORD dwHand;
	DWORD dwItemId;
	int i;

	pbCur = *ppbCur;
#line 294
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (!hClient)
		return 2;
	pszName = ClientGetName(hClient);
	if (!pszName)
		return 2;
	if (PlrSave2NameLength(pszName, 16) < 1)
		return 2;
	pbNext = pbCur + sizeof(tHeader);
	if (pbNext > pbEnd)
		return 1;
	memset(&tHeader, 0, sizeof(tHeader));
	tHeader.dwMagic = SAVE2_MAGIC;
	tHeader.dwVersion = SAVE2_VERSION;
	StormSStrCopy(tHeader.szName, pszName, 2147483647);
	tHeader.dwFlags = ClientGetFlags(hClient);
	if (ptGame->fExpansion)
		tHeader.dwFlags |= 32;
	tHeader.bClass = (BYTE)ClientGetClass(hClient);
	tHeader.bLevel = (BYTE)D2CommonStatsUnitGetValue(hPlayer, 12);
	tHeader.dwCreateTime = ClientGetSaveField2c(hClient);
	tHeader.dwSaveTime = time(NULL);
	tHeader.dwField34 = ClientGetSaveField34(hClient);
	tHeader.dwSeed = ptGame->dwSeed;
	tHeader.bStats = 16;
	tHeader.bSkills = 30;
#line 333
	if (ClientsGetWeaponSwitch(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__)))
		tHeader.dwWeaponSwitch |= 1;
	for (i = 0; i < 16; i++)
	{
		ClientGetPair(hClient, i, &nSkill, &dwHand, &dwItemId);
#line 347
		D2ASSERT(nSkill < HOTKEY_LEFT_FLAG);
		tHeader.awHotkeys[i][0] = (WORD)(nSkill | (dwHand ? HOTKEY_LEFT_FLAG : 0));
		tHeader.awHotkeys[i][1] = PlrSave2GetItemIndex(hPlayer, dwItemId);
	}
	hSkill = (void *)D2CommonUnitGetLeftSkill(hPlayer);
	if (hSkill)
	{
		tHeader.wLeftSkill = (WORD)D2CommonSkillsGetNodeType(hSkill);
		tHeader.wLeftItem = PlrSave2GetItemIndex(hPlayer, D2CommonSkillsGetNodeItemId(hSkill));
	}
	hSkill = (void *)D2CommonUnitGetRightSkill(hPlayer);
	tHeader.wRightSkill = (WORD)D2CommonSkillsGetNodeType(hSkill);
	tHeader.wRightItem = PlrSave2GetItemIndex(hPlayer, D2CommonSkillsGetNodeItemId(hSkill));
	D2CommonUnitGetPlayerSwapLeftSkill(hPlayer, &nSkillId, &dwItemId);
	tHeader.wSwapLeftSkill = (WORD)nSkillId;
	tHeader.wSwapLeftItem = PlrSave2GetItemIndex(hPlayer, dwItemId);
	D2CommonUnitGetPlayerSwapRightSkill(hPlayer, &nSkillId, &dwItemId);
	tHeader.wSwapRightSkill = (WORD)nSkillId;
	tHeader.wSwapRightItem = PlrSave2GetItemIndex(hPlayer, dwItemId);
	tHeader.abTown[ptGame->bDifficultyLevel] = ClientGetAct(hClient) | 128;
	memset(tHeader.abComponentGfx, 255, sizeof(tHeader.abComponentGfx));
	memset(tHeader.abComponentColors, 255, sizeof(tHeader.abComponentColors));
	D2CommonINVENTORYWriteSaveHeaderItems(hPlayer, tHeader.abComponentGfx, tHeader.abComponentColors);
	PlrSave2WriteHireling(ptGame, hPlayer, &tHeader);
	memcpy(pbCur, &tHeader, sizeof(tHeader));
	*ppbCur = pbNext;
	return 0;
}

static __inline int PlrSave2WriteQuests(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (!ptPlrInfo)
		return 2;
	memset(&tQuests, 0, sizeof(tQuests));
	tQuests.dwTag = 560951127;
	tQuests.dwField04 = 6;
	tQuests.wSize = sizeof(tQuests);
	for (i = 0; i < 3; i++)
		D2CommonQuestRecordCopyOut(ptPlrInfo->apQuestRecords[i], tQuests.abQuests[i], 96, 1);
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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (!ptPlrInfo)
		return 2;
	memset(&tWaypoints, 0, sizeof(tWaypoints));
	tWaypoints.wTag = 21335;
	tWaypoints.dwField02 = 1;
	tWaypoints.wSize = sizeof(tWaypoints);
	for (i = 0; i < 3; i++)
		D2CommonWaypointExportHistory(ptPlrInfo->apwWaypoints[i], tWaypoints.abWaypoints[i]);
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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (!ptPlrInfo)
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
	BYTE abBits[2];
	int anValues[16];
	BYTE *pbCur;
	int nValue;
	int nCount;
	int i;

	pbCur = *ppbCur;
	if (pbCur + 68 > pbEnd)
		return 1;
	if (!UnitGetStats(hPlayer))
		return 2;
	*(WORD *)pbCur = SAVE2_TAG_STATS;
	pbCur += 2;
	memset(abBits, 0, sizeof(abBits));
	nCount = 0;
	for (i = 0; i < 16; i++)
	{
		nValue = D2CommonStatsUnitGetBaseValue(hPlayer, i);
		if (nValue)
		{
			abBits[i >> 3] |= (BYTE)gdwBitMasks[i & 7];
			anValues[nCount] = nValue;
			nCount++;
		}
	}
	memcpy(pbCur, abBits, sizeof(abBits));
	pbCur += sizeof(abBits);
	memcpy(pbCur, anValues, nCount * sizeof(int));
	*ppbCur = pbCur + nCount * sizeof(int);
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
	if (!hPlayer->ptInventory)
		return 2;
	ptNode = D2CommonINVENTORYGetTrackedListHead(hPlayer->ptInventory);
	if (ptNode)
	{
		hCorpse = SUnitFind(ptGame, UNIT_PLAYER, D2CommonINVENTORYNodeGetTrackedKey(ptNode));
		if (hCorpse)
			wCount = 1;
	}
	if (pbCur + 4 > pbEnd)
		return 1;
	*(WORD *)pbCur = SAVE2_TAG_CORPSES;
	pbCur += 2;
	*(WORD *)pbCur = wCount;
	pbCur += 2;
	if (hCorpse)
	{
		if (pbCur + sizeof(tCorpse) > pbEnd)
			return 1;
		tCorpse.nX = (int)D2CommonUnitGetX(hCorpse);
		tCorpse.nY = (int)D2CommonUnitGetY(hCorpse);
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
	if (hGolem && hGolem->dwClassId == IRON_GOLEM_CLASS && hGolem->ptInventory)
	{
		ptNode = D2CommonINVENTORYGetCategoryListHead(hGolem->ptInventory);
		if (ptNode)
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
			if (hItem)
				fItem = TRUE;
		}
	}
	pbFlag = pbCur;
	*pbCur++ = (BYTE)fItem;
	if (fItem)
	{
		nLength = PlrSavePackItem(ptGame, hItem, pbCur, pbEnd - pbCur, FALSE, fLeaving);
		if (nLength <= 0)
			*pbFlag = 0;
		pbCur += nLength;
	}
	*ppbCur = pbCur;
	return 0;
}

static __inline int PlrSave2WriteSkills(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd)
{
	BYTE *pbCur;
	int nClass;
	int nSkill;

	pbCur = *ppbCur;
	if (pbCur + 32 > pbEnd)
		return 1;
	*(WORD *)pbCur = SAVE2_TAG_SKILLS;
	pbCur += 2;
#line 567
	nClass = (int)ClientGetClass(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__));
	if (nClass >= 7)
		return 2;
	for (nSkill = sganSkillFirst[nClass]; nSkill < sganSkillFirst[nClass] + sganSkillCount[nClass]; nSkill++)
		*pbCur++ = (BYTE)D2CommonSkillsCalcNodeLevel(hPlayer, D2CommonSkillsFindByKey(hPlayer, nSkill, -1), 0);
	*ppbCur = pbCur;
	return 0;
}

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
	if (!hPlayer || hPlayer->eType != UNIT_PLAYER)
	{
		nResult = 2;
		goto failed;
	}
	nResult = PlrSave2WriteHeader(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteQuests(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteWaypoints(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteIntro(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteStats(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteSkills(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteItems(ptGame, hPlayer, &pbCur, pbEnd, fTrade, fLeaving);
	if (nResult)
		goto failed;
	nResult = PlrSave2WriteCorpses(ptGame, hPlayer, &pbCur, pbEnd, fLeaving);
	if (nResult)
		goto failed;
	if (ptGame->fExpansion)
	{
		nResult = PlrSave2WriteHirelingItems(ptGame, hPlayer, &pbCur, pbEnd, fLeaving);
		if (nResult)
			goto failed;
		nResult = PlrSave2WriteGolem(ptGame, hPlayer, &pbCur, pbEnd, fLeaving);
		if (nResult)
			goto failed;
	}
	nSize = pbCur - pbBuffer;
	*pnSize = nSize;
	((SAVE2HEADER *)pbBuffer)->dwSize = nSize;
	((SAVE2HEADER *)pbBuffer)->dwChecksum = FogComputeChecksum(pbBuffer, nSize);
	return 0;
failed:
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
	if (nProgress < 8 && ptGame->bDifficultyLevel > 1)
		return 14;
	if (wFlags & 32)
	{
		if (nProgress < 5 && ptGame->bDifficultyLevel > 0)
			return 13;
	}
	else if (nProgress < 4 && ptGame->bDifficultyLevel > 0)
		return 13;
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

static __inline void PlrSave2AttachUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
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
	if (FogComputeChecksum(ptHeader, nSize) != dwChecksum)
		return 6;
	if (nSize != ptHeader->dwSize)
		return 5;
	if (ptHeader->dwVersion <= 91 || ptHeader->dwVersion > SAVE2_VERSION)
		return 7;
	ptHeader->szName[15] = 0;
	pszName = ClientGetName(hClient);
	if (!pszName)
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
	ClientsSetWeaponSwitch(hClient, (BYTE)ptHeader->dwWeaponSwitch & 1);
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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(*phPlayer);
	if (!ptPlrInfo)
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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (ptWaypoints->wTag != 21335)
		return 16;
	for (i = 0; i < 3; i++)
	{
		wTag = *(WORD *)ptWaypoints->abWaypoints[i];
		if (wTag != 258 && wTag != 257 && wTag != 0)
			return 16;
		D2CommonWaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], ptWaypoints->abWaypoints[i]);
	}
	*ppbCur = pbNext;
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
	nCount = FogCountBits(pbBits, nBytes);
	if (pbCur + nCount * sizeof(int) > pbEnd)
		return 18;
	nRead = 0;
	pnValue = (int *)pbCur;
	for (i = 0; i < nStats; i++)
	{
		if (pbBits[i >> 3] & gdwBitMasks[i & 7])
		{
			D2CommonStatsUnitSetValue(hPlayer, i, pnValue[nRead++]);
		}
		else
			D2CommonStatsUnitSetValue(hPlayer, i, 0);
	}
	*ppbCur = pbCur + nRead * sizeof(int);
	return 0;
}

int __fastcall PlrSave2ReadSkills(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion, int nSkills)
{
	BYTE *pbSkills;
	CLIENT *hClient;
	int nClass;
	BYTE bLevel;
	int i;

	pbSkills = *ppbCur + 2;
	if (pbSkills > pbEnd)
		return 19;
	if (*(WORD *)*ppbCur != SAVE2_TAG_SKILLS)
		return 19;
#line 1304
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (!hClient)
		return 19;
	nClass = (int)ClientGetClass(hClient);
	for (i = 0; i < nSkills; i++)
	{
		if (i <= sganSkillCount[nClass])
		{
			bLevel = pbSkills[i];
			if (bLevel)
				SkillsSetLevel(hPlayer, sganSkillFirst[nClass] + i, bLevel, TRUE);
		}
	}
	SCmdSendSkillList(hClient, hPlayer);
	SkillsRefreshUnit(hPlayer);
	*ppbCur = pbSkills + nSkills;
	return 0;
}

static __inline int PlrSave2ReadItems(GAME *ptGame, UNIT *hUnit, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	BYTE *pbCur;
	int nRead;

	pbCur = *ppbCur;
	nRead = 0;
	if (PlrSaveReadItems(ptGame, hUnit, pbCur, dwVersion, pbEnd - pbCur, FALSE, &nRead))
		return 20;
	*ppbCur = pbCur + nRead;
	return 0;
}

int __fastcall PlrSave2ReadCorpses(GAME *ptGame, UNIT *hPlayer, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	CLIENT *hClient;
	UNIT *hCorpse;
	BYTE *pbCur;
	WORD wCount;
	int nCount;
	int i;

	pbCur = *ppbCur;
#line 1370
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (!hClient)
		return 21;
	if (pbCur + 4 > pbEnd)
		return 21;
	if (*(WORD *)pbCur != SAVE2_TAG_CORPSES)
		return 21;
	pbCur += 2;
	wCount = *(WORD *)pbCur;
	pbCur += 2;
	if (wCount > 1)
		return 21;
	for (i = 0, nCount = wCount; i < nCount; i++)
	{
		pbCur += 12;
		if (pbCur > pbEnd)
			return 21;
		hCorpse = SUnitCreate(UNIT_PLAYER, hPlayer->dwClassId, 0, 0, ptGame, NULL, 1, 17, 0);
		if (!hCorpse)
			return 21;
		hCorpse->dwFlags0 &= ~4;
		SUnitSetClient(hCorpse, hClient);
		D2CommonUnitSetPlayerName(hCorpse, ClientGetName(hClient));
		SUnitInitSeed(hCorpse, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
		D2CommonStatsUnitSetActiveStateBit(hCorpse, 7, 1);
		hCorpse->dwFlags0 &= ~16;
		D2CommonINVENTORYSetOwnerId(hCorpse->ptInventory, hPlayer->dwId);
		if (PlrSave2ReadItems(ptGame, hCorpse, &pbCur, pbEnd, dwVersion))
			return 21;
		D2CommonINVENTORYAppendTrackedNode(hPlayer->ptInventory, hCorpse->dwId, 0, 1);
		SCmdSendAllCorpse(ptGame, hPlayer->dwId, hCorpse->dwId, 1);
	}
	*ppbCur = pbCur;
	return 0;
}

UNIT *__fastcall PlrSave2RestoreHireling(GAME *ptGame, UNIT *hPlayer, SAVE2HIRE *ptHire, DWORD dwVersion)
{
	int nMaxLevel;
	HIRELINGTXT *ptMercStats;
	PETDATA tData;
	UNIT *hHireling;
	DWORD dwExperience;
	DWORD dwDead;
	int nLevel;
	int nNext;

	if (!ptHire->dwExperience && !ptHire->dwSeed && !ptHire->wName)
		return NULL;
	ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(ptHire->wHireId, 1);
	if (!ptMercStats)
		return NULL;
	ptHire->wName += ptMercStats->wNameFirst;
	if (ptHire->wName > ptMercStats->wNameLast)
		ptHire->wName = ptMercStats->wNameFirst;
	dwDead = ptHire->dwFlags & 65536;
	hHireling = SUnitNpcRestoreHire(ptGame, hPlayer, ptHire->wName, ptHire->dwSeed, ptHire->wHireId, ptMercStats->Class, dwDead);
	if (!hHireling)
		return NULL;
	tData.dwSeed = ptHire->dwSeed;
	tData.dwHireId = ptHire->wName;
	tData.dwField08New = ptHire->wHireId;
	PlayerPetsSetData(hPlayer, 7, hHireling->dwId, &tData);
	D2CommonStatsUnitGetValue(hPlayer, 12);
	nMaxLevel = D2CommonDataTblsGetMaxLevel(0);
	dwExperience = ptHire->dwExperience;
	nLevel = 1;
	if ((DWORD)D2CommonStatsUnitGetValue(hHireling, 13) < dwExperience)
		D2CommonStatsUnitSetValue(hHireling, 13, dwExperience);
	SUnitMsgUnitStat(hHireling, 13, dwExperience);
	while (1)
	{
		ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(ptHire->wHireId, nLevel);
		if (!ptMercStats)
		{
			SUnitFree(ptGame, hHireling);
			return NULL;
		}
		nNext = nLevel + 1;
		if (nNext > nMaxLevel || dwExperience < (DWORD)D2CommonMonsterKillsLogCalcExperience(nNext, ptMercStats->exp_lvl))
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
	if (!hHireling->ptInventory)
		hHireling->ptInventory = (void *)D2CommonINVENTORYCreate(hHireling->dwMemPool, hHireling->dwId, 1, hHireling->dwClassId, 0);
	return hHireling;
}

int __fastcall PlrSave2ReadHirelingItems(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, BYTE **ppbCur, BYTE *pbEnd, DWORD dwVersion)
{
	BYTE *pbCur;
	BYTE *pbItems;

	pbCur = *ppbCur;
	if (!ptGame->fExpansion)
		return 0;
	pbItems = pbCur + 2;
	if (pbItems > pbEnd)
		return 0;
	if (*(WORD *)pbCur != SAVE2_TAG_HIRELING)
		return 22;
	if (hHireling)
	{
		if (PlrSave2ReadItems(ptGame, hHireling, &pbItems, pbEnd, dwVersion))
			return 22;
		ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
		ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
		if (!SUnitIsDead(hHireling))
			D2CommonStatsUnitSetValue(hHireling, 6, D2CommonStatsUnitCalcMaxHp(hHireling));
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
	D2CommonITEMSUnpackBrief(pbCur, nSize, TRUE, &tBrief);
	if (tBrief.dwClassId == -1)
		return FALSE;
	hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbCur, nSize, TRUE, &tBrief, &nSize, dwVersion);
	if (!hItem)
		return FALSE;
	pbCur += nSize;
	A2Q3Nothing(ptGame, hItem);
	hParent = hItem;
	nSockets = tBrief.nSockets;
	for (j = 0; j < nSockets; j++)
	{
		nSize = pbEnd - pbCur;
		D2CommonITEMSUnpackBrief(pbCur, nSize, TRUE, &tBrief);
		hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbCur, nSize, TRUE, &tBrief, &nSize, dwVersion);
		if (!hItem)
		{
			SUnitFree(ptGame, hParent);
			return FALSE;
		}
		pbCur += nSize;
		A2Q3Nothing(ptGame, hItem);
		D2CommonUnitSetMode(hItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hPlayer, hItem->dwId, hParent->dwId, &nResult, FALSE, TRUE, FALSE))
		{
			SUnitFree(ptGame, hParent);
			return FALSE;
		}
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
		hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hPlayer, 90);
		if (!hSkill)
			return 23;
		D2CommonUnitSetSkillThirdCached(hPlayer, hSkill);
		if (!PlrSave2CreateGolemItem(ptGame, hPlayer, &hItem, &pbCur, pbEnd, dwVersion))
			return 23;
		D2CommonUnitSetMode(hItem, 3);
#line 1630
		ClientSetField42c(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hItem->dwId);
	}
	*ppbCur = pbCur;
	return 0;
}

static __inline DWORD PlrSave2GetItemId(UNIT *hPlayer, DWORD dwIdx)
{
	void *ptNode;
	UNIT *hItem;
	DWORD dwCur;

	if (hPlayer->ptInventory)
	{
		dwCur = 1;
		ptNode = D2CommonINVENTORYGetCategoryListHead(hPlayer->ptInventory);
		while (ptNode)
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
			ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
			if (dwCur == dwIdx)
				return hItem->dwId;
			dwCur++;
		}
	}
	return (DWORD)-1;
}

void __fastcall PlrSave2FinishLoad(GAME *ptGame, UNIT *hPlayer, int nLife, int nMana)
{
	PLRINFO *ptPlrInfo;
	CLIENT *hClient;
	int nValue;
	int nLevel;
	int i;

#line 1667
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	nValue = D2CommonStatsUnitGetValue(hPlayer, 14);
	if (nValue < 0 || nValue > (int)D2CommonUnitCalcGoldLimit(hPlayer))
		UnitStatSet(hPlayer, 14, 0);
	nValue = D2CommonStatsUnitGetValue(hPlayer, 15);
	if (nValue < 0 || nValue > (int)D2CommonUnitCalcGoldBankLimit(hPlayer))
		UnitStatSet(hPlayer, 15, 0);
	D2CommonStatsUnitSetValue(hPlayer, 10, D2CommonStatsUnitCalcMaxStamina(hPlayer));
	for (i = 0; i < 16; i++)
	{
		DWORD dwItemId;
		DWORD dwHand;
		int nSkill;

		ClientGetPair(hClient, i, &nSkill, &dwHand, &dwItemId);
		if (dwItemId)
		{
			dwItemId = PlrSave2GetItemId(hPlayer, dwItemId);
			ClientSetPair(hClient, i, nSkill, dwHand, dwItemId);
		}
	}
	if (ptPlrInfo->dwLeftItemIdx)
		ptPlrInfo->dwLeftItemIdx = PlrSave2GetItemId(hPlayer, ptPlrInfo->dwLeftItemIdx);
	if (ptPlrInfo->dwRightItemIdx)
		ptPlrInfo->dwRightItemIdx = PlrSave2GetItemId(hPlayer, ptPlrInfo->dwRightItemIdx);
	if (ptPlrInfo->dwSwapLeftItemIdx)
		ptPlrInfo->dwSwapLeftItemIdx = PlrSave2GetItemId(hPlayer, ptPlrInfo->dwSwapLeftItemIdx);
	if (ptPlrInfo->dwSwapRightItemIdx)
		ptPlrInfo->dwSwapRightItemIdx = PlrSave2GetItemId(hPlayer, ptPlrInfo->dwSwapRightItemIdx);
	if (ptPlrInfo->dwLeftSkillId)
		SkillsSetCurrent(hPlayer, TRUE, ptPlrInfo->dwLeftSkillId, ptPlrInfo->dwLeftItemIdx);
	if (ptPlrInfo->dwRightSkillId)
		SkillsSetCurrent(hPlayer, FALSE, ptPlrInfo->dwRightSkillId, ptPlrInfo->dwRightItemIdx);
	D2CommonStatsUnitSetValue(hPlayer, 6, nLife);
	D2CommonStatsUnitSetValue(hPlayer, 8, nMana);
	D2CommonStatsUnitSetValue(hPlayer, 68, 100);
	D2CommonStatsUnitSetValue(hPlayer, 67, 100);
	D2CommonStatsUnitSetValue(hPlayer, 69, 100);
	nLevel = D2CommonStatsUnitGetBaseValue(hPlayer, 12);
	D2CommonStatsUnitSetValue(hPlayer, 30, D2CommonDataTblsGetExperience(hPlayer->dwClassId, nLevel));
	if (ClientsGetWeaponSwitch(hClient))
		SCmdSendWeaponSwitch(hClient);
}

static __inline int PlrSave2NewCharacter(GAME *ptGame, CLIENT *hClient, UNIT **phPlayer)
{
	PLRINFO *ptPlrInfo;
	UNIT *hPlayer;
	DWORD dwClass;
	BYTE bAct;

	ClientMarkNew(hClient);
	dwClass = ClientGetClass(hClient);
	hPlayer = SUnitCreate(UNIT_PLAYER, dwClass, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSave2AttachUnit(ptGame, hPlayer, hClient);
	GuildsClientCreated(hClient, 0, TRUE);
	SUnitMsgSendUnit(ptGame, hPlayer, hClient);
	bAct = ClientGetAct(hClient);
	PlrEvalInit(ptGame, hPlayer, bAct);
	PlayerAddStartItems(hPlayer, ptGame, bAct);
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	ptPlrInfo->dwLeftSkillId = 0;
	ptPlrInfo->dwRightSkillId = 0;
	if (!bAct)
	{
		switch (dwClass)
		{
		case 1:
			SkillsSetCurrent(hPlayer, FALSE, SKILL_SORCERESS_START, -1);
			ptPlrInfo->dwRightSkillId = 36;
			break;
		case 2:
			SkillsSetCurrent(hPlayer, FALSE, SKILL_RAISESKELETON, -1);
			ptPlrInfo->dwRightSkillId = 70;
			break;
		}
	}
	QuestsPlayerStarted(ptGame, hPlayer, TRUE);
	*phPlayer = hPlayer;
	return 0;
}

static const int sganPlrSave2Errors[25] = { 0, 14, 9, 14,
 9, 14, 14, 1, 24, 23, 21, 20, 19, 17, 18, 2, 3, 11, 4, 5, 7, 8, 10, 10, 14 };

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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	for (i = 0; i < 3; i++)
		D2CommonQuestRecordCopyAndSweep(ptPlrInfo->apQuestRecords[i], ptQuests->abQuests[i], 96, 1);
	*ppbCur = pbNext;
	return 0;
}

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
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	for (i = 0; i < 3; i++)
	{
		PlrIntroSetMetBits(ptPlrInfo->ptIntro[i], ptIntro->adwMet[i]);
		PlrIntroSetIntroducedBits(ptPlrInfo->ptIntro[i], ptIntro->adwIntroduced[i]);
	}
	*ppbCur = pbNext;
	return 0;
}

int __fastcall PlrSave2LoadCharacter(GAME *ptGame, CLIENT *hClient, BYTE *pbData, int nSize, UNIT **phPlayer, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	SAVE2HEADER *ptHeader;
	UNIT *hPlayer = NULL;
	UNIT *hHireling;
	BYTE *pbCur;
	BYTE *pbEnd;
	DWORD dwVersion;
	int nResult;
	int nLife;
	int nMana;

	pbCur = pbData;
	pbEnd = pbData + nSize;
	*phPlayer = NULL;
	if (!hClient)
	{
		nResult = 3;
		goto lbFailed;
	}
	nResult = PlrSave2ReadHeader(ptGame, hClient, &pbCur, pbEnd, phPlayer);
	if (nResult)
	{
		if (nResult == 2 && pbCur == pbEnd)
		{
			GameLog(5, "[CLIENT]  PlayerCreate: %s", ClientGetName(hClient));
			return PlrSave2NewCharacter(ptGame, hClient, phPlayer);
		}
		goto lbFailed;
	}
	hPlayer = *phPlayer;
	ptHeader = (SAVE2HEADER *)pbData;
	dwVersion = ptHeader->dwVersion;
	nResult = PlrSave2ReadQuests(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto lbFailed;
	nResult = PlrSave2ReadWaypoints(ptGame, hPlayer, &pbCur, pbEnd, dwVersion);
	if (nResult)
		goto lbFailed;
	nResult = PlrSave2ReadIntro(ptGame, hPlayer, &pbCur, pbEnd);
	if (nResult)
		goto lbFailed;
	nResult = PlrSave2ReadStats(ptGame, hPlayer, &pbCur, pbEnd, dwVersion, ptHeader->bStats);
	if (nResult)
		goto lbFailed;
	nLife = D2CommonStatsUnitGetValue(hPlayer, 6);
	nMana = D2CommonStatsUnitGetValue(hPlayer, 8);
	nResult = PlrSave2ReadSkills(ptGame, hPlayer, &pbCur, pbEnd, dwVersion, ptHeader->bSkills);
	if (nResult)
		goto lbFailed;
	nResult = PlrSave2ReadItems(ptGame, hPlayer, &pbCur, pbEnd, dwVersion);
	if (nResult)
		goto lbFailed;
	nResult = PlrSave2ReadCorpses(ptGame, hPlayer, &pbCur, pbEnd, dwVersion);
	if (nResult)
		goto lbFailed;
	hHireling = PlrSave2RestoreHireling(ptGame, hPlayer, &ptHeader->tHire, dwVersion);
	nResult = PlrSave2ReadHirelingItems(ptGame, hPlayer, hHireling, &pbCur, pbEnd, dwVersion);
	if (nResult)
		goto lbFailed;
	if (hHireling)
		MonsterAIHirelingSendStats(ptGame, hPlayer, 1);
	nResult = PlrSave2ReadGolem(ptGame, hPlayer, &pbCur, pbEnd, dwVersion);
	if (nResult)
		goto lbFailed;
	PlrSave2FinishLoad(ptGame, hPlayer, nLife, nMana);
	return 0;
lbFailed:
	if (nResult < 0 || nResult >= 25)
		nResult = 1;
	if (hPlayer)
	{
		if (D2CommonUnitGetPathRoom(hPlayer))
			D2CommonDungeonRoomAddNode((GAMEROOM *)D2CommonUnitGetPathRoom(hPlayer), hPlayer->eType, hPlayer->dwId);
		SUnitFree(ptGame, hPlayer);
	}
	ClientSetPlayerUnit(hClient, NULL);
	return sganPlrSave2Errors[nResult];
}
