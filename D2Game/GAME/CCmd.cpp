/* The statement logic of CCmdCheckJoin follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\CCmd.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "CCmd.h"
#include "Clients.h"
#include "Game.h"
#include "../PLAYER/PlrMsg.h"
#include "SCmd.h"
#include "D2Net.h"

#define CHARACTER_SAVE_SIZE	8192

BOOL __fastcall CCmdStringIsTerminated(const char *psz, int nMax)
{
	int i;

	for (i = 0; i < nMax; i++)
		if (!*psz++)
			return TRUE;
	return FALSE;
}

DWORD __fastcall CCmdCheckJoin(DWORD dwGameId, DWORD dwVersion, char *szName)
{
	DWORD dwError;
	DWORD dwGame;
	GAME *ptGame;
	CLIENT *ptClient;
	char *szOther;
	char *psz;
	BOOL fValid;
	int i;

	dwError = 0;
	if (dwGameId != 1)
		return 6;
	dwGame = GameFindById(1);
	if (!dwGame)
		return 6;
	ptGame = GameLockByHandle(dwGame);
	if (ptGame == NULL)
		return 6;
	if (dwVersion != 10)
		dwError = 16;
	else if (ptGame->nNumClients >= 8)
		dwError = 15;
	else
	{
		fValid = FALSE;
		if (szName[0] != 0 && szName[1] != 0)
		{
			psz = szName;
			for (i = 0; i < 16; i++)
			{
				if (*psz++ == 0)
				{
					fValid = TRUE;
					break;
				}
			}
		}
		if (fValid)
		{
			for (ptClient = ClientsGetFirst(ptGame); ptClient; ptClient = ClientsGetNext(ptClient))
			{
				szOther = ClientGetName(ptClient);
				if (szOther && SStrCmpI(szOther, szName, 16) == 0)
				{
					dwError = 6;
					break;
				}
			}
		}
		else
			dwError = 6;
	}
	GameUnlock(ptGame);
	return dwError;
}

void __fastcall ProcessCltSysMessage(SRVMSG *ptMsg, DWORD dwLength)
{
	DWORD dwClientId;
	DWORD dwError;
	DWORD dwResult;
	DWORD dwJoinArg1;
	DWORD dwJoinArg2;
	char szName[51];

	dwClientId = ptMsg->dwClientId;
	ptMsg = (SRVMSG *)&ptMsg->uPacket;
	switch (*(BYTE *)ptMsg)
	{
	case 102:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		if (GameCheckCreatePacket(dwClientId, ptPacket))
		{
			GameCreateFromPacket(dwClientId, ptPacket->tCreate.szGameName, ptPacket->tCreate.bGameType, ptPacket->tCreate.bClass, ptPacket->tCreate.szPlrName, ptPacket->tCreate.wArena, ptPacket->tCreate.dwFlags, ptPacket->tCreate.bArenaType, ptPacket->tCreate.bField2b, ptPacket->tCreate.bField2c, ptPacket->tCreate.bDifficulty, ptPacket->tCreate.bLocale, 0, 0);
			return;
		}
		GameLog(3, "[HACKLIST]  ProcessCltSysMessage(D2CLTSYS_NEWGAME)");
#line 272
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	}
	case 108:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		GameReceivePing(dwClientId, ptPacket->t6.dwTick, ptPacket->t6.dwDelay);
		return;
	}
	case 103:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		if (ptEventCallbackTable == NULL)
		{
			dwError = CCmdCheckJoin(ptPacket->tJoin.wGameId, ptPacket->tJoin.dwVersion, ptPacket->tJoin.szName);
			if (dwError)
			{
				SCmdSendJoinError(dwClientId, dwError);
#line 300
				D2NetServerHackList(dwClientId, D2_THIS_FILE, __LINE__);
			}
		}
		szName[0] = 0;
		if (GameJoin(dwClientId, ptPacket->tJoin.wGameId, ptPacket->tJoin.bClass, ptPacket->tJoin.szName, ptPacket->tJoin.dwToken, szName, &dwResult, ptPacket->tJoin.bLocale, &dwJoinArg1, &dwJoinArg2))
		{
			GameJoinDone(dwClientId, ptPacket->tJoin.wGameId, ptPacket->tJoin.bClass, ptPacket->tJoin.szName, szName, dwResult, ptPacket->tJoin.bLocale, dwJoinArg1, dwJoinArg2);
			return;
		}
		GameLog(3, "[HACKLIST]  ProcessCltSysMessage(D2CLTSYS_JOINGAME)");
#line 330
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	}
	case 104:
		if (GameValidateEndGame(dwClientId))
			GameOnEndGame(dwClientId, 1);
		return;
	case 105:
		if (GameCanListGames(dwClientId))
		{
			GameSendGameList(dwClientId);
			return;
		}
		GameLog(3, "[HACKLIST]  ProcessCltSysMessage(D2CLTSYS_JOINLIST)");
#line 355
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	case 106:
		if (GameValidateJoinAct(dwClientId))
		{
			GameOnJoinAct(dwClientId);
			return;
		}
		GameLog(3, "[HACKLIST]  ProcessCltSysMessage(D2CLTSYS_JOINACT)");
#line 365
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	case 107:
	{
		SRVPACKET5 *ptPkt = (SRVPACKET5 *)ptMsg;
#line 381
		D2ASSERT(ptPkt->dwTotalSize < CHARACTER_SAVE_SIZE);
		if (GameCanReceiveSave(dwClientId))
		{
			GameReceiveDataChunk(dwClientId, (SRVPACKET *)ptPkt);
			return;
		}
		GameLog(3, "[HACKLIST]  ProcessCltSysMessage(D2CLTSYS_OPENCHAR)");
#line 386
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	}
	case 109:
		if (GameValidateDisconnect(dwClientId))
		{
			GameOnDisconnect(dwClientId, 0);
			return;
		}
		GameLog(3, "[HACKLIST]  ProcessCltSysMessage(D2CLTSYS_FORCEDISCONNECT)");
#line 396
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	case 111:
		GameKickClient(dwClientId);
		return;
	}
}

void __fastcall ProcessClientMessage(SRVMSG *ptMsg, DWORD dwLength)
{
	DWORD dwClientId;
	BYTE *pbCommand;
	GAME *ptGame;
	CLIENT *ptClient;
	UNIT *hUnit;

	dwClientId = ptMsg->dwClientId;
	pbCommand = &ptMsg->uPacket.bCmd;
	ptGame = GameLockByClient(dwClientId);
	if (ptGame == NULL)
		return;
	ptClient = ClientsFindInGame(ptGame, dwClientId);
#line 441
	D2ASSERT(ptClient);
	ptClient->dwTick = GetTickCount();
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (UnitGetType(hUnit) == UNIT_PLAYER && PlrMsgHandleCommand(ptGame, hUnit, pbCommand, dwLength) >= 3 && ptGame->bGameType != 3)
	{
		GameLog(3, "[HACKLIST]  ProcessClientMessage: Client %d '%s' believed to be cheating. Command was %d", dwClientId, ptClient->szName, *pbCommand);
#line 489
		GameRemoveClient(ptGame, dwClientId, D2_THIS_FILE, __LINE__);
	}
	GameUnlock(ptGame);
}
