#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PartyScreen.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../OBJECTS/objrgn.h"
#include "PartyScreen.h"
#include "Player.h"
#include "../UNIT/Party.h"
#include "../UNIT/Friendly.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"

#define PARTY_MSG_CMD			90
#define PARTY_MSG_EVENT			7
#define PARTY_NONE				65535
#define PARTY_MIN_LEVEL			9
#define STAT_LEVEL				12
#define UNIT_PLAYER				0

typedef void (__fastcall *PFNGAMEUNITCALLBACK)(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall PartyScreenTellLeft(GAME *ptGame, UNIT *hPlayer, void *pArg);
void __fastcall PartyScreenInviteEach(GAME *ptGame, UNIT *hPlayer, void *pArg);
void __fastcall PartyScreenResetEach(GAME *ptGame, UNIT *hPlayer, void *pArg);
void __fastcall PartyScreenSendMsg(CLIENT *ptClient, DWORD dwUnitId, BYTE bKind);
DWORD __fastcall PlayerListGetHostileTick(UNIT *hPlayer, UNIT *hUnit);
void __fastcall PlayerListSetHostileTick(UNIT *hPlayer, UNIT *hUnit, DWORD dwTick);
void __fastcall PlrSaveSendEventMsg(UNIT *hUnit, BYTE bEvent, char *szName);

struct PARTYJOINARG
{
 	UNIT		*hTarget;
 	UNIT		*hUnit;
 	WORD		wParty;
 	BYTE		unobserved_0a[2];
};
typedef struct PARTYJOINARG PARTYJOINARG;

void __fastcall PartyScreenJoinEach(GAME *ptGame, UNIT *hPlayer, void *pArg);

typedef void (__fastcall *PFNPARTYCOMMAND)(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult);
struct PARTYCOMMAND
{
	PFNPARTYCOMMAND	pfnProcess;
};
typedef struct PARTYCOMMAND PARTYCOMMAND;

#line 569
DWORD __fastcall ClientTestFlags(CLIENT *ptClient, WORD wMask);
void __fastcall PartyScreenSendMsg(CLIENT *ptClient, DWORD dwUnitId, BYTE bKind);

void __fastcall PartyScreenOnLoot(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	int nKind;
	CLIENT *ptClient;

#line 74
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	if (!ClientTestFlags(ptClient, 4))
		return;
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListTestFlag(hUnit, hTarget, 1) != dwArg)
		PlayerListSetFlag(ptGame, hUnit, hTarget, 1, dwArg);
	SCmdSendPlayerInfo(hUnit, hTarget);
	SCmdSendPlayerInfo(hTarget, hUnit);
	switch (hUnit->dwClassId)
	{
	case 0:
	case 1:
	case 6:
		nKind = dwArg ? 2 : 11;
		break;
	default:
		nKind = dwArg ? 1 : 10;
		break;
	}
#line 101
	PartyScreenSendMsg(SUnitGetClient(hTarget, D2_THIS_FILE, __LINE__), hUnit->dwId, nKind);
}

void __fastcall PartyScreenSendMsg(CLIENT *ptClient, DWORD dwUnitId, BYTE bKind)
{
	GAMEPLAYERMSG tMsg;
	int i;

	for (i = 0; i < (int)(sizeof(tMsg) / sizeof(DWORD)); i++)
		((DWORD *)&tMsg)[i] = 0;
	tMsg.bCmd = PARTY_MSG_CMD;
	tMsg.bSubKind = bKind;
	tMsg.bEvent = PARTY_MSG_EVENT;
	tMsg.bColor = 3;
	tMsg.dwArg = dwUnitId;
	switch (bKind)
	{
	case 1:
		tMsg.bColor = 4;
		break;
	case 2:
		tMsg.bColor = 4;
		break;
	case 3:
		tMsg.bColor = 8;
		break;
	case 4:
		tMsg.bColor = 0;
		break;
	case 5:
		tMsg.bColor = 2;
		break;
	case 6:
		tMsg.bColor = 9;
		break;
	case 7:
		tMsg.bColor = 2;
		break;
	case 8:
		tMsg.bColor = 2;
		break;
	case 9:
		tMsg.bColor = 9;
		break;
	case 10:
		tMsg.bColor = 9;
		break;
	case 11:
		tMsg.bColor = 9;
		break;
	}
	SCmdSendSystemMsg(ptClient, (SCMDSYSTEMMSG *)&tMsg);
}

void __fastcall PartyScreenOnHear(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListTestFlag(hUnit, hTarget, 2) != dwArg)
		PlayerListSetFlag(ptGame, hUnit, hTarget, 2, dwArg);
	SCmdSendPlayerInfo(hUnit, hTarget);
	SCmdSendPlayerInfo(hTarget, hUnit);
}

void __fastcall PartyScreenOnSquelch(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListTestFlag(hUnit, hTarget, 4) != dwArg)
		PlayerListSetFlag(ptGame, hUnit, hTarget, 4, dwArg);
	SCmdSendPlayerInfo(hUnit, hTarget);
	SCmdSendPlayerInfo(hTarget, hUnit);
}
void __fastcall PartyScreenOnAccept(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PARTYJOINARG tArg;
	WORD wParty;
	int i;

	wParty = SUnitGetParty(hTarget);
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListGetState(hUnit, hTarget) != 2)
	{
		PlayerListSendState(hTarget, hUnit);
		PlayerListSendState(hUnit, hTarget);
		return;
	}
	if (wParty == PARTY_NONE)
	{
		wParty = PartyCreate(ptGame);
		PartyAddPlayer(ptGame, wParty, hTarget);
		PartyAddPlayer(ptGame, wParty, hUnit);
		PlayerListRefresh(ptGame, hTarget);
	}
	else
	{
		PartyAddPlayer(ptGame, wParty, hUnit);
	}
	PlayerListRefresh(ptGame, hUnit);
#line 233
	PartyScreenSendMsg(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget->dwId, 8);
	for (i = 0; i < (int)(sizeof(tArg) / sizeof(DWORD)); i++)
		((DWORD *)&tArg)[i] = 0;
	tArg.hTarget = hTarget;
	tArg.hUnit = hUnit;
	tArg.wParty = wParty;
	SUnitForEachPlayer(ptGame, PartyScreenJoinEach, &tArg);
}

void __fastcall PartyScreenJoinEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	PARTYJOINARG *ptArg;
	UNIT *hOther;
	WORD wParty;

	ptArg = (PARTYJOINARG *)pArg;
	wParty = SUnitGetParty(hPlayer);
	PlayerListAdd(ptGame, hPlayer, ptArg->hTarget);
	PlayerListAdd(ptGame, ptArg->hTarget, hPlayer);
	PlayerListAdd(ptGame, hPlayer, ptArg->hUnit);
	PlayerListAdd(ptGame, ptArg->hUnit, hPlayer);
	hOther = ptArg->hTarget;
	if (hPlayer->dwId != hOther->dwId)
	{
		if (SUnitGetParty(hPlayer) == PARTY_NONE)
		{
			if (PlayerListGetState(hOther, hPlayer) == 4)
			{
				PlayerListSetState(hPlayer, hOther, 2);
			}
			else
			{
				PlayerListSetState(hOther, hPlayer, 0);
				PlayerListSetState(hPlayer, hOther, 1);
			}
		}
		else
		{
			PlayerListSetState(hOther, hPlayer, 1);
			PlayerListSetState(hPlayer, hOther, 1);
		}
	}
	hOther = ptArg->hUnit;
	if (hPlayer->dwId != hOther->dwId)
	{
		if (SUnitGetParty(hPlayer) == PARTY_NONE)
		{
			if (PlayerListGetState(hOther, hPlayer) == 4)
			{
				PlayerListSetState(hPlayer, hOther, 2);
			}
			else
			{
				PlayerListSetState(hOther, hPlayer, 0);
				PlayerListSetState(hPlayer, hOther, 1);
			}
		}
		else
		{
			PlayerListSetState(hOther, hPlayer, 1);
			PlayerListSetState(hPlayer, hOther, 1);
		}
	}
	if (wParty == ptArg->wParty && wParty != PARTY_NONE && hPlayer != ptArg->hUnit)
	{
#line 183
		PartyScreenSendMsg(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), ptArg->hUnit->dwId, 7);
	}
	PlayerListSendState(hPlayer, ptArg->hTarget);
	PlayerListSendState(hPlayer, ptArg->hUnit);
	SCmdSendAllParty(ptGame, hPlayer);
}

#line 37
void __fastcall PartyScreenOnCancel(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListGetState(hUnit, hTarget) == 4)
	{
		if (SUnitGetParty(hTarget) == PARTY_NONE)
			PlayerListSetState(hUnit, hTarget, 0);
		else
			PlayerListSetState(hUnit, hTarget, 1);
		if (SUnitGetParty(hUnit) == PARTY_NONE)
			PlayerListSetState(hTarget, hUnit, 0);
		else
			PlayerListSetState(hTarget, hUnit, 1);
#line 274
		PartyScreenSendMsg(SUnitGetClient(hTarget, D2_THIS_FILE, __LINE__), hUnit->dwId, 6);
	}
	PlayerListSendState(hUnit, hTarget);
	PlayerListSendState(hTarget, hUnit);
}

void __fastcall PartyScreenOnInvite(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (!PlayerListGetState(hUnit, hTarget))
	{
		PlayerListSetState(hUnit, hTarget, 4);
		PlayerListSetState(hTarget, hUnit, 2);
#line 306
		PartyScreenSendMsg(SUnitGetClient(hTarget, D2_THIS_FILE, __LINE__), hUnit->dwId, 5);
	}
	PlayerListSendState(hUnit, hTarget);
	PlayerListSendState(hTarget, hUnit);
}

void __fastcall PartyScreenOnLeave(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	WORD t79 = SUnitGetParty(hUnit);
	PartyForEach(ptGame, t79, PartyScreenTellLeft, hUnit);
	PartyRemovePlayer(ptGame, hUnit);
}
#line 173

void __fastcall PartyScreenTellLeft(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hLeaver;

	hLeaver = (UNIT *)pArg;
	if (hPlayer == hLeaver)
		return;
#line 323
	PartyScreenSendMsg(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hLeaver->dwId, 9);
}

void __fastcall PartyScreenOnHostile(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	WORD wParty;
	BOOL fDeclared;
	DWORD dwRoom;

	dwRoom = D2CommonUnitGetPathRoom(hUnit);
	if (!dwRoom || !D2CommonDungeonRoomIsTown(dwRoom) || D2CommonStatsUnitGetBaseValue(hUnit, STAT_LEVEL) < PARTY_MIN_LEVEL || D2CommonStatsUnitGetBaseValue(hTarget, STAT_LEVEL) < PARTY_MIN_LEVEL)
	{
		*pnResult = 1;
		return;
	}
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListTestFlag(hUnit, hTarget, 8) == dwArg)
	{
		PlayerListSendFlags(ptGame, hUnit, hTarget);
		PlayerListSendFlags(ptGame, hTarget, hUnit);
		return;
	}
	if (!PlayerListTestFlag(hUnit, hTarget, 8) && D2CommonStatsUnitGetValue(hTarget, STAT_LEVEL) < PARTY_MIN_LEVEL)
		return;
	fDeclared = FALSE;
	if (dwArg)
	{
		if (PlayerListGetHostileTick(hUnit, hTarget) > GetTickCount())
		{
			SUnitSetEvent(hUnit, 18, hUnit);
			PlrSaveSendEventMsg(hUnit, 16, NULL);
			PlayerListSendFlags(ptGame, hUnit, hTarget);
			PlayerListSendFlags(ptGame, hTarget, hUnit);
			return;
		}
		PlayerListSetHostileTick(hUnit, hTarget, GetTickCount() + 60000);
		wParty = SUnitGetParty(hTarget);
		if (wParty == PARTY_NONE)
		{
			FriendlySetHostile(ptGame, hUnit, hTarget);
			FriendlySetHostile(ptGame, hTarget, hUnit);
#line 412
			PartyScreenSendMsg(SUnitGetClient(hTarget, D2_THIS_FILE, __LINE__), hUnit->dwId, 3);
		}
		else if (D2CommonStatsUnitGetBaseValue(hUnit, STAT_LEVEL) >= PARTY_MIN_LEVEL)
		{
			PartyForEach(ptGame, wParty, PartyScreenInviteEach, hUnit);
		}
		PlayerRemovePortal(ptGame, hUnit);
		fDeclared = TRUE;
	}
	else
	{
		FriendlyClearHostile(ptGame, hUnit, hTarget);
#line 493
		PartyScreenSendMsg(SUnitGetClient(hTarget, D2_THIS_FILE, __LINE__), hUnit->dwId, 4);
	}
	if (fDeclared)
	{
		wParty = SUnitGetParty(hUnit);
		if (wParty != PARTY_NONE && wParty == SUnitGetParty(hTarget))
		{
			wParty = SUnitGetParty(hUnit);
			PartyForEach(ptGame, wParty, PartyScreenTellLeft, hUnit);
			PartyRemovePlayer(ptGame, hUnit);
		}
	}
}

void __fastcall PartyScreenInviteEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hUnit;

	hUnit = (UNIT *)pArg;
	if (hUnit == hPlayer)
		return;
	if (D2CommonStatsUnitGetBaseValue(hPlayer, STAT_LEVEL) < PARTY_MIN_LEVEL)
		return;
	FriendlySetHostile(ptGame, hUnit, hPlayer);
	FriendlySetHostile(ptGame, hPlayer, hUnit);
#line 391
	PartyScreenSendMsg(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hUnit->dwId, 3);
}

void __fastcall PartyScreenReset(GAME *ptGame, UNIT *hUnit)
{
	SUnitForEachPlayer(ptGame, PartyScreenResetEach, hUnit);
}

void __fastcall PartyScreenResetEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hUnit;

	hUnit = (UNIT *)pArg;
	if (hPlayer == hUnit)
	{
		PlayerListSetState(hPlayer, hPlayer, 1);
		SCmdSendPlayerInfo(hPlayer, hPlayer);
		return;
	}
	PlayerListSetState(hPlayer, hUnit, 0);
	if (SUnitGetParty(hPlayer) == PARTY_NONE)
		PlayerListSetState(hUnit, hPlayer, 0);
	else
		PlayerListSetState(hUnit, hPlayer, 1);
	SCmdSendPlayerInfo(hPlayer, hUnit);
	SCmdSendPlayerInfo(hUnit, hPlayer);
}

static const PARTYCOMMAND sgcptPartyCommands[10] =
{
	{ NULL },
	{ PartyScreenOnLoot },
	{ PartyScreenOnHear },
	{ PartyScreenOnSquelch },
	{ PartyScreenOnHostile },
	{ NULL },
	{ PartyScreenOnInvite },
	{ PartyScreenOnCancel },
	{ PartyScreenOnAccept },
	{ PartyScreenOnLeave },
};

int __fastcall PartyScreenCommand(GAME *ptGame, UNIT *hUnit, int eCommand  , DWORD dwUnitId, DWORD dwArg)
{
	UNIT *hTarget;
	int nResult;

	nResult = 0;
	hTarget = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
	if (hTarget && sgcptPartyCommands[eCommand].pfnProcess)
	{
#line 562
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgcptPartyCommands[eCommand].pfnProcess),
			"sgcptPartyCommands[eCommand].pfnProcess");
		sgcptPartyCommands[eCommand].pfnProcess(ptGame, hUnit, hTarget, dwArg, &nResult);
		if (nResult)
			return 3;
	}
	return 0;
}
