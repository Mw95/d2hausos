/* The statement logic of SUnitMsgSendUnit, SUnitMsgSendAllStates, SUnitMsgSendChangedStates and SUnitMsgUnitStatDelta follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\SUnitMsg.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterMsg.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrMsg.h"
#include "PlayerList.h"
#include "SUnit.h"
#include "SUnitMsg.h"
#include "../AI/AiGeneral.h"
#include "../ITEMS/ItemMode.h"
#include "MinMax.h"

void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient);
#define OBJFLAG_SEND		4
#define PLAYERLIST_4		4
#define PLAYERLIST_2		2

void __fastcall SUnitMsgSendAllStates(UNIT *hUnit, CLIENT *ptClient);
void __fastcall SUnitMsgSendChangedStates(UNIT *hUnit, CLIENT *ptClient);

static __inline void *UnitReadPath(UNIT *hUnit)
{
	if (hUnit == NULL)
		return NULL;
	return hUnit->ptPath;
}

void __fastcall SUnitMsgSendUnit(GAME *ptGame  , UNIT *hUnit , CLIENT *ptClient  )
{
	GAMECOORD tPos;
	WORD wClassId;
	UNIT *hClientPlayer;
	UNIT *hPlayer;
	UNIT *hTarget;
	DWORD dwTargetId;
	void *pInventory;
	MONSTATS *ptMonStats;
	void *hSkill;
	short nSkill;
	int i;

	wClassId = (WORD)UnitGetClass(hUnit);
	UnitGetPosition(hUnit, &tPos);
	hClientPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		SCmdSendPlayerWithInfo(ptClient, hUnit->dwId, (BYTE)hUnit->dwClassId, hUnit->uTypeData.ptPlrInfo->szName, (WORD)tPos.dwX, (WORD)tPos.dwY);
		break;
	case UNIT_ITEM:
		if (!UnitReadFlag0(hUnit, UNITFLAG0_SENT))
			break;
		if (UnitGetMode(hUnit) == ITEMMODE_ONGROUND && UnitReadFlag0(hUnit, UNITFLAG0_OWNED))
			SCmdSendItemDropped(ptClient, hClientPlayer, hUnit, 0);
		else
			SCmdSendItemNoOwner(ptClient, hUnit, 0);
		break;
	case UNIT_OBJECT:
		SCmdSendObjectAt(ptClient, S2C_OBJECT_STATE, UNIT_OBJECT, hUnit->dwId, (WORD)hUnit->dwClassId, (WORD)tPos.dwX, (WORD)tPos.dwY, (BYTE)hUnit->dwMode, hUnit->uTypeData.ptObjectData->bKind);
		if (hUnit->uTypeData.ptObjectData->ptTypeData->SubClass & OBJFLAG_SEND)
		{
			SCmdSendObject(ptClient, hUnit);
			if (wClassId == OBJECT_PORTAL)
			{
				hTarget = SUnitGetPortalTarget(ptGame, hUnit);
				dwTargetId = -1;
				if (hTarget)
					dwTargetId = UnitGetId(hTarget);
				SCmdSendPortalOwner(ptGame, ptClient, UnitGetId(hUnit), dwTargetId);
			}
		}
		break;
	case UNIT_MONSTER:
		if (SUnitIsDead(hUnit) && StatsUnitTestStateGroupB(hUnit))
			break;
		SCmdSendNewMonster(ptClient, hUnit);
		StatsUnitSetValue(hUnit, STATS_PIERCE_IDX, (WORD)(tPos.dwY + tPos.dwX), 0);
		if (UnitGetClass(hUnit) == MONSTER_EVILHUT)
			SCmdSendUnitWord98(ptClient, hUnit->dwId, AiGetSpawnClass(hUnit));
		ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptMonStats)
		{
			for (i = 0; i < 8; i++)
			{
				if (((BYTE *)&ptMonStats->SendSkills)[i >> 3] & gdwBitMasks[i & 7])
				{
					nSkill = ptMonStats->Skill[i];
					if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
					{
						hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
						if (hSkill)
							SCmdSendSkill(ptClient, hUnit, nSkill, (BYTE)SkillsCalcNodeLevel(hUnit, hSkill, 0), 0);
					}
				}
			}
		}
		SUnitMsgSendAllStates(hUnit, ptClient);
		SUnitMsgSendQueued(hUnit, ptClient);
		break;
	case UNIT_MISSILE:
		MissilesSendToClient(ptClient, ptGame, hUnit, PathGetVelocity(UnitReadPath(hUnit)));
		break;
	default:
		SCmdSendUnitClass(ptClient, 9, (BYTE)hUnit->eType, hUnit->dwId, (BYTE)hUnit->dwClassId, (WORD)tPos.dwX, (WORD)tPos.dwY);
		break;
	}
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		PlrMsgSendStats(hUnit, ptClient);
		if (SUnitIsDead(hUnit) && StatsGetState(hUnit, STATE_PLAYERBODY))
		{
			pInventory = UnitReadInventory(hUnit);
			hPlayer = SUnitFind(ptGame, UNIT_PLAYER, INVENTORYGetOwnerId(pInventory));
#line 181
			D2ASSERT(hPlayer);
			SCmdSendCorpseOwner(ptClient, hPlayer, hUnit, (hUnit->dwFlags >> 12) & 1);
		}
		else
			PlayerSendItems(hUnit, ptClient);
		SUnitMsgSendAllStates(hUnit, ptClient);
		PlrMsgSendMode(ptGame, hUnit, ptClient);
		SUnitMsgSendQueued(hUnit, ptClient);
		SUnitMsgSendChat(hUnit, ptClient);
		break;
	case UNIT_MONSTER:
		MonsterSendMode(ptGame, hUnit, ptClient);
		if (StatsGetState(hUnit, STATE_VALKYRIE) || UnitGetClass(hUnit) == MONSTER_IRONGOLEM || UnitGetClass(hUnit) == MONSTER_SHADOWWARRIOR || UnitGetClass(hUnit) == MONSTER_SHADOWMASTER)
			PlayerSendItems(hUnit, ptClient);
		break;
	case UNIT_ITEM:
		INVENTORYModeSendGroundItem(hUnit, ptClient);
		break;
	case UNIT_ROOMTILE:
		return;
	}
}

#pragma pack(push, 1)
struct STATEALLPACKET
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bSize;
	BYTE		abBits[244];
};
struct STATEONPACKET
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bSize;
	BYTE		bState;
	BYTE		abBits[244];
};
#pragma pack(pop)

static __inline void SUnitMsgWriteStats(BITBUFFER *ptBits, const UNITSTATENTRY *ptEntries, int nEntries)
{
	ITEMSTATCOSTTXT *ptStat;
	int nStat;
	int nValue;
	int nMin;
	int nMax;
	WORD wLayer;
	int i;

	for (i = 0; i < nEntries; i++)
	{
		wLayer = ptEntries[i].wLayer;
		nStat = ptEntries[i].wStat;
		nValue = ptEntries[i].nValue;
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat && ptStat->send_bits > 0)
		{
			if (ptStat->send_bits < 32)
			{
				if (ptStat->abFlags[0] & gdwBitMasks[ITEMSTATCOSTTXT_FLAG_signed])
				{
					nMax = (1 << (ptStat->send_bits - 1)) - 1;
					nMin = -1 << (ptStat->send_bits - 1);
					nValue = D2Min(D2Max(nValue, nMin), nMax);
				}
				else
				{
					nMax = (1 << ptStat->send_bits) - 1;
					nValue = D2Min(D2Max(nValue, 0), nMax);
				}
			}
			BitManipWrite(ptBits, nStat, 9);
			if (ptStat->send_param_bits)
				BitManipWrite(ptBits, wLayer, ptStat->send_param_bits);
			BitManipWrite(ptBits, nValue, ptStat->send_bits);
		}
	}
	BitManipWrite(ptBits, 511, 9);
}

void __fastcall SUnitMsgSendAllStates(UNIT *hUnit, CLIENT *ptClient)
{
	STATEALLPACKET tPacket;
	UNITSTATENTRY atEntries[16];
	DWORD adwStates[8];
	BITBUFFER tBits;
	STATESTXT *ptState;
	const DWORD *pdwStates;
	void *hList;
	int nWords;
	int nState;
	int nBit;
	int nBase;
	int nEntries;
	int nSize;
	int i;

	if (hUnit == NULL || ptClient == NULL)
		return;
	pdwStates = StatsUnitGetPendingFlags(hUnit);
	nWords = (sgptDataTables->nNumStates + 31) / 32;
	memcpy(adwStates, pdwStates, nWords * sizeof(DWORD));
	tPacket.bCmd = 170;
	tPacket.bType = (BYTE)UnitGetType(hUnit);
	tPacket.dwUnitId = UnitGetId(hUnit);
	BitManipInitBuffer(&tBits, tPacket.abBits, sizeof(tPacket.abBits));
	for (i = 0, nBase = 0; i < nWords; i++, nBase += 32)
	{
		nBit = BitManipFindFirstBit(adwStates[i]);
		while (nBit >= 0)
		{
			adwStates[i + (nBit >> 5)] &= gdwInvBitMasks[nBit & 31];
			nState = nBit + nBase;
			ptState = StatesGetRec(nState);
			if (ptState == NULL)
			{
				nBit = BitManipFindFirstBit(adwStates[i]);
				continue;
			}
			if (ptState->abFlags[0] & gdwBitMasks[STATESTXT_FLAG_nosend])
			{
				nBit = BitManipFindFirstBit(adwStates[i]);
				continue;
			}
			BitManipWrite(&tBits, nState, 8);
			hList = StatsFindListByState(hUnit, nState);
			if (hList)
			{
				nEntries = StatsListGetEntries(hList, atEntries, 16);
				if (nEntries > 0)
				{
					BitManipWrite(&tBits, 1, 1);
					SUnitMsgWriteStats(&tBits, atEntries, nEntries);
				}
				else
					BitManipWrite(&tBits, 0, 1);
			}
			else
				BitManipWrite(&tBits, 0, 1);
			nBit = BitManipFindFirstBit(adwStates[i]);
		}
	}
	BitManipWrite(&tBits, 255, 8);
	nSize = BitManipGetBytesUsed(&tBits) + 7;
	tPacket.bSize = (BYTE)nSize;
	SCmdSendStates(ptClient, (const BYTE *)&tPacket, nSize);
}

void __fastcall SUnitMsgSendChangedStates(UNIT *hUnit, CLIENT *ptClient)
{
	STATEONPACKET tPacket;
	UNITSTATENTRY atEntries[16];
	DWORD adwStates[8];
	BITBUFFER tBits;
	STATESTXT *ptState;
	const DWORD *pdwStates;
	void *hList;
	DWORD eType;
	DWORD dwUnitId;
	int nWords;
	int nState;
	int nBit;
	int nBase;
	int nEntries;
	int nSize;
	int i;

	if (hUnit == NULL || ptClient == NULL)
		return;
	pdwStates = StatsUnitGetChangedFlags(hUnit);
	nWords = (sgptDataTables->nNumStates + 31) / 32;
	memcpy(adwStates, pdwStates, nWords * sizeof(DWORD));
	eType = UnitGetType(hUnit);
	dwUnitId = UnitGetId(hUnit);
	for (i = 0, nBase = 0; i < nWords; i++, nBase += 32)
	{
		nBit = BitManipFindFirstBit(adwStates[i]);
		while (nBit >= 0)
		{
			adwStates[i + (nBit >> 5)] &= gdwInvBitMasks[nBit & 31];
			nState = nBit + nBase;
			ptState = StatesGetRec(nState);
			if (ptState == NULL)
			{
				nBit = BitManipFindFirstBit(adwStates[i]);
				continue;
			}
			if (ptState->abFlags[0] & gdwBitMasks[STATESTXT_FLAG_nosend])
			{
				nBit = BitManipFindFirstBit(adwStates[i]);
				continue;
			}
			if (StatsGetState(hUnit, nState))
			{
				hList = StatsFindListByState(hUnit, nState);
				if (hList)
				{
					nEntries = StatsListGetEntries(hList, atEntries, 16);
					if (nEntries > 0)
					{
						tPacket.bCmd = 168;
						tPacket.bType = (BYTE)eType;
						tPacket.dwUnitId = dwUnitId;
						tPacket.bState = (BYTE)nState;
						BitManipInitBuffer(&tBits, tPacket.abBits, sizeof(tPacket.abBits));
						SUnitMsgWriteStats(&tBits, atEntries, nEntries);
						nSize = BitManipGetBytesUsed(&tBits) + 8;
						tPacket.bSize = (BYTE)nSize;
						SCmdSendStates(ptClient, (const BYTE *)&tPacket, nSize);
					}
					else
						SCmdSendStateOn(ptClient, (BYTE)eType, dwUnitId, nState);
				}
				else
					SCmdSendStateOn(ptClient, (BYTE)eType, dwUnitId, nState);
			}
			else
				SCmdSendStateOff(ptClient, (BYTE)eType, dwUnitId, nState);
			nBit = BitManipFindFirstBit(adwStates[i]);
		}
	}
}

void __fastcall SUnitMsgSendStates(UNIT *hUnit, CLIENT *ptClient, BOOL bAll)
{
	if (bAll)
		SUnitMsgSendAllStates(hUnit, ptClient);
	else
		SUnitMsgSendChangedStates(hUnit, ptClient);
}

void __fastcall SUnitMsgSendOverlay(UNIT *hUnit, CLIENT *ptClient)
{
	void *hList;
	int nOverlay;

	hList = StatsFindListByMask(hUnit, 128);
	if (hList == NULL)
		return;
	nOverlay = StatsListGetValueB(hList, STATS_UNIT_DOOVERLAY);
	if (nOverlay < 0 || nOverlay > sgptDataTables->nNumOverlays)
		return;
	SCmdSendOverlay(ptClient, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)nOverlay);
}

void __fastcall SUnitMsgSendRemove(UNIT *hUnit  , CLIENT *ptClient )
{
	SCmdSendUnitRemove(ptClient, S2C_UNIT_DESPAWN, (BYTE)hUnit->eType, hUnit->dwId);
}

void __fastcall SUnitMsgSendChat(UNIT *hUnit  , CLIENT *ptClient )
{
	SCMDCHATDATA tChatData;
	void *hChatNode;
	UNIT *hPlayer;

	hChatNode = hUnit ? hUnit->ptChatNode : NULL;
	if (hChatNode)
	{
	ClientGetGame(ptClient);
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (hPlayer && UnitGetType(hUnit) == UNIT_PLAYER)
	{
		if (PlayerListTestFlag(hPlayer, hUnit, PLAYERLIST_4))
			return;
		if (PlayerListTestFlag(hUnit, hPlayer, PLAYERLIST_2))
			return;
	}
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.dwId = UnitGetId(hUnit);
	tChatData.bType = (BYTE)UnitGetType(hUnit);
	tChatData.szName[0] = 0;
	tChatData.bKind = 5;
	tChatData.field_02 = ChatNodeGetMessageByte(hChatNode);
	memset(tChatData.bCustomText, 0, sizeof(tChatData.bCustomText));
	ChatNodeCopyString(hChatNode, (char *)tChatData.bCustomText);
	SCmdSendChat(ptClient, &tChatData);
	return;
	}
	SCmdSendUnitTypeId(ptClient, S2C_CLEAR_UNIT_OVERHEAD_TEXT, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit));
}

#define SCMD_UNITEVENT			44

void __fastcall SUnitNpcSendUnitEvent(UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hOther;
	SCMDUNITEVENT tPacket;

	hOther = hUnit->hEventUnit;
	if (hOther && ClientGetPlayerUnit(ptClient, FALSE) != hOther)
		return;
	tPacket.bCmd = SCMD_UNITEVENT;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.bType = (BYTE)UnitGetType(hUnit);
	tPacket.wEvent = hUnit->wEvent;
	SCmdSendUnitSound(ptClient, &tPacket);
}

struct UNITMSG
{
	struct UNITMSG	*ptNext;
	BYTE		bCmd;
	BYTE		unobserved_05[3];
};

struct UNITMSGTARGET
{
	struct UNITMSG	tHead;
	WORD		wSkillId;
	BYTE		bLevel;
	BYTE		bTargetType;
	DWORD		dwTargetId;
	BYTE		bItemEffect;
};

struct UNITMSGPOINT
{
	struct UNITMSG	tHead;
	WORD		wSkillId;
	BYTE		bLevel;
	BYTE		unobserved_0b;
	WORD		wX;
	WORD		wY;
	BYTE		bItemEffect;
};

struct UNITMSGLIFE
{
	struct UNITMSG	tHead;
	BYTE		bType;
	BYTE		unobserved_09[3];
	DWORD		dwUnitId;
	BYTE		bShare;
	BYTE		unobserved_11[3];
};

struct UNITMSGSTAT
{
	struct UNITMSG	tHead;
	DWORD		dwUnitId;
	BYTE		bStat;
	BYTE		unobserved_0d[3];
	DWORD		dwValue;
};

struct UNITMSGSTATDELTA
{
	struct UNITMSG	tHead;
	DWORD		dwUnitId;
	BYTE		bStat;
	BYTE		unobserved_0d[3];
	DWORD		dwOld;
	DWORD		dwNew;
};

struct UNITMSGEVENT
{
	struct UNITMSG	tHead;
	BYTE		bArg;
	BYTE		unobserved_09;
	WORD		wArg1;
	WORD		wArg2;
	BYTE		unobserved_0e[2];
	DWORD		dwUnitType;
	DWORD		dwUnitId;
	DWORD		dwTargetType;
	DWORD		dwTargetId;
	DWORD		dwArg3;
	DWORD		dwArg4;
};

struct UNITMSGWORD
{
	struct UNITMSG	tHead;
	WORD		wValue;
	BYTE		unobserved_0a[2];
};

struct UNITMSGSKILLDONE
{
	struct UNITMSG	tHead;
	BYTE		bUnitType;
	BYTE		unobserved_09[3];
	DWORD		dwUnitId;
	WORD		wSkillId;
	BYTE		unobserved_12[2];
};

struct UNITMSGSKILL
{
	struct UNITMSG	tHead;
	DWORD		dwItemId;
	WORD		wSkillId;
	BYTE		bLeft;
	BYTE		unobserved_0f;
};

void SUnitMsgQueue(UNIT *hUnit, struct UNITMSG *ptMsg)	/* FIT: external only for the fold order of the link: every caller expands it, nothing in 1.10 shows a copy (static before) */
{
	if (hUnit->ptMsgFirst == NULL)
		hUnit->ptMsgFirst = ptMsg;
	if (hUnit->ptMsgLast)
		hUnit->ptMsgLast->ptNext = ptMsg;
	hUnit->ptMsgLast = ptMsg;
	UnitRoomAddToChangedList(hUnit);
}

void __fastcall SUnitMsgItemEffectOn(UNIT *hUnit, int nSkillId, int nLevel, DWORD dwTargetType, DWORD dwTargetId, BYTE bItemEffect)
{
	struct UNITMSGTARGET *ptMsg;

#line 633
	ptMsg = (struct UNITMSGTARGET *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGTARGET));
	ptMsg->tHead.bCmd = 153;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->wSkillId = (WORD)nSkillId;
	ptMsg->bLevel = (BYTE)nLevel;
	ptMsg->bTargetType = (BYTE)dwTargetType;
	ptMsg->dwTargetId = dwTargetId;
	ptMsg->bItemEffect = bItemEffect;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgItemEffectAt(UNIT *hUnit, int nSkillId, int nLevel, int nX, int nY, BYTE bItemEffect)
{
	struct UNITMSGPOINT *ptMsg;

#line 656
	ptMsg = (struct UNITMSGPOINT *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGPOINT));
	ptMsg->tHead.bCmd = 154;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->wSkillId = (WORD)nSkillId;
	ptMsg->bLevel = (BYTE)nLevel;
	ptMsg->wX = (WORD)nX;
	ptMsg->wY = (WORD)nY;
	ptMsg->bItemEffect = bItemEffect;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue)
{
	struct UNITMSGSTAT *ptMsg;

#line 674
	D2ASSERT(wStat < ((BYTE) - 1));
#line 676
	ptMsg = (struct UNITMSGSTAT *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGSTAT));
	ptMsg->tHead.bCmd = 158;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->dwUnitId = UnitGetId(hUnit);
	ptMsg->bStat = (BYTE)wStat;
	ptMsg->dwValue = dwValue;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it; SUnitMsgSendQueued still sends the message */
void __fastcall SUnitMsgUnitStatDelta(UNIT *hUnit, WORD wStat, DWORD dwOld, DWORD dwNew)
{
	struct UNITMSGSTATDELTA *ptMsg;

#line 693
	D2ASSERT(wStat < ((BYTE) - 1));
	if (dwOld == dwNew)
		return;
#line 698
	ptMsg = (struct UNITMSGSTATDELTA *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGSTATDELTA));
	ptMsg->tHead.bCmd = 161;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->dwUnitId = UnitGetId(hUnit);
	ptMsg->bStat = (BYTE)wStat;
	ptMsg->dwOld = dwOld;
	ptMsg->dwNew = dwNew;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgLifeShare(UNIT *hUnit, BYTE bShare)
{
	struct UNITMSGLIFE *ptMsg;

#line 718
	ptMsg = (struct UNITMSGLIFE *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGLIFE));
	memset(ptMsg, 0, sizeof(struct UNITMSGLIFE));
	ptMsg->tHead.bCmd = 171;
	ptMsg->bType = (BYTE)UnitGetType(hUnit);
	ptMsg->dwUnitId = UnitGetId(hUnit);
	ptMsg->bShare = bShare;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wArg1, WORD wArg2, DWORD dwArg3, DWORD dwArg4, BYTE bArg)
{
	struct UNITMSGEVENT *ptMsg;

#line 735
	ptMsg = (struct UNITMSGEVENT *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGEVENT));
	memset(ptMsg, 0, sizeof(struct UNITMSGEVENT));
	ptMsg->tHead.ptNext = NULL;
	ptMsg->tHead.bCmd = 163;
	ptMsg->bArg = bArg;
	ptMsg->wArg1 = wArg1;
	ptMsg->wArg2 = wArg2;
	ptMsg->dwUnitType = UnitGetType(hUnit);
	ptMsg->dwUnitId = UnitGetId(hUnit);
	ptMsg->dwArg3 = dwArg3;
	ptMsg->dwArg4 = dwArg4;
	if (hTarget)
	{
		ptMsg->dwTargetType = UnitGetType(hTarget);
		ptMsg->dwTargetId = UnitGetId(hTarget);
	}
	else
		ptMsg->dwTargetId = -1;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgSkillDone(UNIT *hUnit, int nSkillId)
{
	struct UNITMSGSKILLDONE *ptMsg;

	StatsUnitSetActiveStateBit(hUnit, STATE_SKILL_MOVE, 0);
#line 772
	ptMsg = (struct UNITMSGSKILLDONE *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGSKILLDONE));
	memset(ptMsg, 0, sizeof(struct UNITMSGSKILLDONE));
	ptMsg->tHead.bCmd = 165;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->bUnitType = (BYTE)UnitGetType(hUnit);
	ptMsg->dwUnitId = UnitGetId(hUnit);
	ptMsg->wSkillId = (WORD)nSkillId;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgCmdA4(UNIT *hUnit, int nValue)
{
	struct UNITMSGWORD *ptMsg;

#line 791
	ptMsg = (struct UNITMSGWORD *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGWORD));
	ptMsg->tHead.bCmd = 164;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->wValue = (WORD)nValue;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgCurrentSkill(UNIT *hUnit, BOOL bLeft, WORD wSkillId, DWORD dwItemId)
{
	struct UNITMSGSKILL *ptMsg;

#line 807
	ptMsg = (struct UNITMSGSKILL *)D2ALLOCPOOL(UnitReadMemPool(hUnit), sizeof(struct UNITMSGSKILL));
	ptMsg->tHead.bCmd = S2C_SKILL_TOGGLE;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->bLeft = bLeft;
	ptMsg->wSkillId = wSkillId;
	ptMsg->dwItemId = dwItemId;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient)
{
	struct UNITMSG *ptMsg;
	UNIT *hPlayer;

	for (ptMsg = hUnit->ptMsgFirst; ptMsg; ptMsg = ptMsg->ptNext)
	{
		switch (ptMsg->bCmd)
		{
		case 153:
			SCmdSendUnitAt(ptClient, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), ((struct UNITMSGTARGET *)ptMsg)->bTargetType, ((struct UNITMSGTARGET *)ptMsg)->dwTargetId, ((struct UNITMSGTARGET *)ptMsg)->wSkillId, ((struct UNITMSGTARGET *)ptMsg)->bItemEffect, ((struct UNITMSGTARGET *)ptMsg)->bLevel, 1);
			break;
		case 154:
			SCmdSendTargetPoint(ptClient, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), ((struct UNITMSGPOINT *)ptMsg)->wX, ((struct UNITMSGPOINT *)ptMsg)->wY, ((struct UNITMSGPOINT *)ptMsg)->wSkillId, ((struct UNITMSGPOINT *)ptMsg)->bItemEffect, ((struct UNITMSGPOINT *)ptMsg)->bLevel, 1);
			break;
		case 158:
			SCmdSendUnitStatValue(ptClient, hUnit, ((struct UNITMSGSTAT *)ptMsg)->bStat, ((struct UNITMSGSTAT *)ptMsg)->dwValue);
			break;
		case 161:
			SCmdSendUnitStatDelta(ptClient, hUnit, ((struct UNITMSGSTATDELTA *)ptMsg)->bStat, ((struct UNITMSGSTATDELTA *)ptMsg)->dwOld, ((struct UNITMSGSTATDELTA *)ptMsg)->dwNew);
			break;
		case 164:
			SCmdSendCmdA4(ptClient, ((struct UNITMSGWORD *)ptMsg)->wValue);
			break;
		case 163:
			SCmdSendSkillEvent(ptClient, ((struct UNITMSGEVENT *)ptMsg)->bArg, ((struct UNITMSGEVENT *)ptMsg)->wArg1, ((struct UNITMSGEVENT *)ptMsg)->wArg2, ((struct UNITMSGEVENT *)ptMsg)->dwUnitType, ((struct UNITMSGEVENT *)ptMsg)->dwUnitId, ((struct UNITMSGEVENT *)ptMsg)->dwTargetType, ((struct UNITMSGEVENT *)ptMsg)->dwTargetId, ((struct UNITMSGEVENT *)ptMsg)->dwArg3, ((struct UNITMSGEVENT *)ptMsg)->dwArg4);
			break;
		case 171:
			if (!UnitReadFlag0(hUnit, UNITFLAG0_8000))
			{
				hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
				if (hPlayer && SUnitIsHostile(SUnitGetGame(hPlayer), hPlayer, hUnit))
					SCmdSendUnitLife(ptClient, ((struct UNITMSGLIFE *)ptMsg)->bType, ((struct UNITMSGLIFE *)ptMsg)->dwUnitId, ((struct UNITMSGLIFE *)ptMsg)->bShare);
			}
			break;
		case 165:
			SCmdSendSkillDone(ptClient, ((struct UNITMSGSKILLDONE *)ptMsg)->bUnitType, ((struct UNITMSGSKILLDONE *)ptMsg)->dwUnitId, ((struct UNITMSGSKILLDONE *)ptMsg)->wSkillId);
			break;
		case S2C_SKILL_TOGGLE:
			SCmdSendCurrentSkill(ptClient, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), ((struct UNITMSGSKILL *)ptMsg)->bLeft, ((struct UNITMSGSKILL *)ptMsg)->wSkillId, ((struct UNITMSGSKILL *)ptMsg)->dwItemId);
			break;
		}
	}
}

void __fastcall SUnitMsgFreeQueue(UNIT *hUnit)
{
	struct UNITMSG *ptMsg;
	struct UNITMSG *ptFree;

	ptMsg = hUnit->ptMsgFirst;
	if (ptMsg)
	{
		do
		{
			ptFree = ptMsg;
			ptMsg = ptMsg->ptNext;
#line 963
			D2FREEPOOL(hUnit->pMemPool, ptFree);
		} while (ptMsg);
		hUnit->ptMsgLast = ptMsg;
		hUnit->ptMsgFirst = ptMsg;
	}
}
