/* The statement logic of MsgSend follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\Msg.cpp"
#include "../D2Client.h"
#include "D2Macros.h"
#include <sys/stat.h>	/* FIT: nothing here uses it; MsgSendSavedCharacter needs 21 to 30 names more (a numbering tie) */

DWORD sgdwPingTick = 0;
int sgnProgress = 0;

static BYTE sgabMsgLast[512] = { 0 };
static DWORD sgdwMsgLastTick = 0;

#define D2NET_MAX_MESSAGE_SIZE	512
#define MSG_SAVEPIECE			255

void __fastcall MsgSendCreateGame(const char *pszGameName, DWORD dwArg)
{
	CMSG_00 tMsg;

	tMsg.bCmd = 102;
	SStrCopy(tMsg.szGameName, pszGameName, 2147483647);
	switch (gnGameType)
	{
	case 0:
		tMsg.bGameType = 3;
		break;
	case 6:
		tMsg.bGameType = 1;
		break;
	case 8:
		tMsg.bGameType = 2;
		break;
	default:
		tMsg.bGameType = 0;
		break;
	}
	if (EnvTestFlagsNinthBit())
		tMsg.bClass = (BYTE)EnvGetClass();
	else
		tMsg.bClass = gbPlayerType;
	tMsg.bLanguage = (BYTE)StrGetUseLanguage();
	if (!sgptInitParams->dwGameFlags)
	{
		sgptInitParams->dwGameFlags = 4;
		sgptInitParams->dwGameFlags |= 1048576;
	}
	tMsg.wArena = sgptInitParams->wArena;
	tMsg.dwFlags = sgptInitParams->dwGameFlags;
	tMsg.bArenaType = sgptInitParams->field_1ea[0];
	tMsg.field_2b = sgptInitParams->field_1ea[1];
	tMsg.field_2c = sgptInitParams->field_1ea[2];
	tMsg.bDifficulty = sgptInitParams->bDifficulty;
	SStrCopy(tMsg.szPlrName, gszPlrName, 2147483647);
	D2NetSendToServer(0, &tMsg, sizeof(CMSG_00));
	sgdwMsgBytes += sizeof(CMSG_00);
	sgdwMsgCount++;
}

void __fastcall MsgSendJoinAct(BYTE *pbCmd)
{
	BYTE bCmd = 106;

	D2NetSendToServer(0, &bCmd, 1);
	sgdwMsgBytes += 1;
	sgdwMsgCount++;
}

void __fastcall MsgSendPing(void)
{
	CMSG_06 tMsg;
	DWORD dwTick = GetTickCount();

	if (dwTick - sgdwPingTick < 5000)
		return;
	sgdwPingTick = dwTick;
	tMsg.bCmd = 108;
	tMsg.dwTick = GetTickCount();
	tMsg.dwDelay = GameGetPingMean() >> 1;
	D2NetSendToServer(0, &tMsg, sizeof(CMSG_06));
	sgdwMsgBytes += sizeof(CMSG_06);
	sgdwMsgCount++;
}

DWORD __fastcall MsgSendEndGameAndLeave(void)
{
	BYTE bCmd = 104;
	CLIENTCOMINT *ptComInt;
	int nGameType;

	D2NetSendToServer(0, &bCmd, 1);
	sgdwMsgBytes += 1;
	nGameType = gnGameType;
	sgdwMsgCount++;
	if (nGameType != 0 && nGameType != 1 && nGameType != 6 && nGameType != 7 && nGameType != 8 && nGameType != 9)
	{
		sgfLeave = TRUE;
		sgfInGame = FALSE;
		sgfServerSessionOpen = FALSE;
	}
	if (nGameType == 6 || nGameType == 7)
	{
		ptComInt = (CLIENTCOMINT *)ClientGetComInt();
		nGameType = (int)ptComInt;
		if (ptComInt)
			nGameType = ptComInt->field_98();
	}
	return nGameType;
}

void __fastcall MsgSendJoinGame(WORD wGameId, DWORD dwToken)
{
	CMSG_01 tMsg;

	tMsg.bCmd = 103;
	tMsg.dwToken = dwToken;
	tMsg.wGameId = wGameId;
	tMsg.field_08 = GameGetComInt()->field_58();
	tMsg.bLanguage = (BYTE)StrGetUseLanguage();
	if (EnvTestFlagsNinthBit())
		tMsg.bClass = (BYTE)EnvGetClass();
	else
		tMsg.bClass = gbPlayerType;
	SStrCopy(tMsg.szPlrName, gszPlrName, 2147483647);
	D2NetSendToServer(0, &tMsg, sizeof(CMSG_01));
	sgdwMsgBytes += sizeof(CMSG_01);
	sgdwMsgCount++;
}

void __fastcall MsgSendGameList(void)
{
	BYTE bCmd = 99;

	D2NetSendToServer(0, &bCmd, 1);
	sgdwMsgBytes += 1;
	sgdwMsgCount++;
}

int __fastcall MsgSetProgress(int nPart, int nWhole)
{
	if (!nWhole)
	{
		sgnProgress = nWhole;
		return nPart;
	}
	sgnProgress = nPart * 256 / nWhole;
	return sgnProgress;
}

int __fastcall MsgGetProgress(void)
{
	return sgnProgress;
}

void __fastcall MsgDrawProgressWait(int nPart, int nWhole)
{
	int i;

	nPart *= 8;
	nWhole *= 8;
	for (i = 8; i; i--)
	{
		MsgSetProgress(nPart, nWhole);
		UIDrawLoadingScreen(0);
		Sleep(250);
		nPart++;
	}
}

void __fastcall MsgSendSavedCharacter(BOOL fShow)
{
	char szPath[1024];
	char szFile[500];
	CMSG_05 tMsg;
	FILE *pFile;
	int nSize = 0;
	BYTE *pbData = NULL;
	BYTE *pb;
	int nPieces;
	int nRest;
	int nLen;
	int i, j;

#line 401
	D2ASSERT(gszPlrName[0] != '\0');
	SafesockGetSavePath(szPath, 1024);
	sprintf(szFile, "%s%s.d2s", szPath, gszPlrName);
	pFile = fopen(szFile, "rb");
	if (pFile)
	{
		if (fseek(pFile, 0, 2))
		{
			fclose(pFile);
		}
		else
		{
			nSize = ftell(pFile);
			fseek(pFile, 0, 0);
#line 421
			pbData = (BYTE *)D2ALLOC2(nSize);
			fread(pbData, nSize, 1, pFile);
			fclose(pFile);
		}
	}
#line 472
	D2ASSERT(pbData);
	if (fShow)
		MsgDrawProgressWait(0, 0);
	pb = pbData;
	nPieces = nSize / MSG_SAVEPIECE;
	for (i = 0; i < nPieces; i++)
	{
		tMsg.bCmd = 107;
		tMsg.dwTotal = nSize;
		tMsg.bSize = MSG_SAVEPIECE;
		for (j = 0; j < MSG_SAVEPIECE; j++)
			tMsg.abData[j] = *pb++;
		D2NetSendToServer(0, &tMsg, sizeof(CMSG_05));
		sgdwMsgBytes += sizeof(CMSG_05);
		sgdwMsgCount++;
		if (fShow)
			MsgDrawProgressWait(i, nPieces);
	}
	nRest = nSize - nPieces * MSG_SAVEPIECE;
	tMsg.bCmd = 107;
	tMsg.dwTotal = nSize;
	tMsg.bSize = (BYTE)nRest;
	for (j = 0; j < nRest; j++)
		tMsg.abData[j] = *pb++;
	nLen = nRest + 7;
	D2NetSendToServer(0, &tMsg, nLen);
	sgdwMsgBytes += nLen;
	sgdwMsgCount++;
#line 520
	D2FREE2(pbData);
	MsgSetProgress(nPieces, nPieces);
}

static void __fastcall MsgSend(const void *pMsg, int nLen);

void __fastcall MsgSendCommand(BYTE bCmd)
{
	BYTE bMsg;

	bMsg = bCmd;
	MsgSend(&bMsg, 1);
}

static void __fastcall MsgSend(const void *pMsg, int nLen)
{
	BYTE abBuffer[D2NET_MAX_MESSAGE_SIZE];
	DWORD dwTick;

#line 531
	D2ASSERT(nLen < (D2NET_MAX_MESSAGE_SIZE ));
	dwTick = GetTickCount();
	switch (*(const BYTE *)pMsg)
	{
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 12:
	case 13:
	case 14:
	case 15:
	case 16:
	case 17:
		if (dwTick - sgdwMsgLastTick < 50 && !memcmp(sgabMsgLast, pMsg, nLen))
			return;
		break;
	case 58:
		break;
	default:
		if (dwTick - sgdwMsgLastTick < 200 && !memcmp(sgabMsgLast, pMsg, nLen))
			return;
		break;
	}
	memcpy(sgabMsgLast, pMsg, nLen);
	sgdwMsgLastTick = dwTick;
	memcpy(abBuffer, pMsg, nLen);
	if (D2NetSendToServer(1, abBuffer, nLen))
	{
		sgdwMsgBytes += nLen;
		sgdwMsgCount++;
	}
}

void __fastcall MsgSendCommandWord(BYTE bCmd, WORD wArg1)
{
	CMSG_W tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg1 = wArg1;
	MsgSend(&tMsg, sizeof(CMSG_W));
}

void __fastcall MsgSendCommandTwoWords(BYTE bCmd, WORD wArg1, WORD wArg2)
{
	CMSG_WW tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg2 = wArg2;
	tMsg.wArg1 = wArg1;
	MsgSend(&tMsg, sizeof(CMSG_WW));
}

void __fastcall MsgSendCommandThreeWords(BYTE bCmd, WORD wArg1, WORD wArg2, WORD wArg3)
{
	CMSG_WWW tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg1 = wArg1;
	tMsg.wArg2 = wArg2;
	tMsg.wArg3 = wArg3;
	MsgSend(&tMsg, sizeof(CMSG_WWW));
}

void __fastcall MsgSendCommandFourWords(BYTE bCmd, WORD wArg1, WORD wArg2, WORD wArg3, WORD wArg4)
{
	CMSG_WWWW tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg1 = wArg1;
	tMsg.wArg2 = wArg2;
	tMsg.wArg3 = wArg3;
	tMsg.wArg4 = wArg4;
	MsgSend(&tMsg, sizeof(CMSG_WWWW));
}

void __fastcall MsgSendCommandDword(BYTE bCmd, DWORD dwArg1)
{
	CMSG_D tMsg;

	tMsg.bCmd = bCmd;
	tMsg.dwArg1 = dwArg1;
	MsgSend(&tMsg, sizeof(CMSG_D));
}

void __fastcall MsgSendCommandTwoDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2)
{
	CMSG_DD tMsg;

	tMsg.bCmd = bCmd;
	tMsg.dwArg1 = dwArg1;
	tMsg.dwArg2 = dwArg2;
	MsgSend(&tMsg, sizeof(CMSG_DD));
}

void __fastcall MsgSendCommandThreeDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2, DWORD dwArg3)
{
	CMSG_DDD tMsg;

	tMsg.dwArg1 = dwArg1;
	tMsg.dwArg2 = dwArg2;
	tMsg.bCmd = bCmd;
	tMsg.dwArg3 = dwArg3;
	MsgSend(&tMsg, sizeof(CMSG_DDD));
}

void __fastcall MsgSendCommandFourDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	CMSG_DDDD tMsg;

	tMsg.bCmd = bCmd;
	tMsg.dwArg1 = dwArg1;
	tMsg.dwArg2 = dwArg2;
	tMsg.dwArg3 = dwArg3;
	tMsg.dwArg4 = dwArg4;
	MsgSend(&tMsg, sizeof(CMSG_DDDD));
}

void __fastcall MsgSendPartyCommandFlag(DWORD dwCommand, DWORD dwUnitId, BOOL fFlagState)
{
	CMSG_5D tMsg;

	memset(&tMsg, 0, sizeof(CMSG_5D));
	tMsg.bCmd = 93;
	tMsg.bCommand = (BYTE)dwCommand;
	tMsg.dwUnitId = dwUnitId;
	if (fFlagState)
		tMsg.bFlagState = 1;
	MsgSend(&tMsg, sizeof(CMSG_5D));
}

void __fastcall MsgSendPartyCommand(DWORD dwCommand, DWORD dwUnitId)
{
	CMSG_5E tMsg;

	memset(&tMsg, 0, sizeof(CMSG_5E));
	tMsg.bCmd = 94;
	tMsg.bCommand = (BYTE)dwCommand;
	tMsg.dwUnitId = dwUnitId;
	MsgSend(&tMsg, sizeof(CMSG_5E));
}

void __fastcall MsgSendChat(const CMSG_NAMED *ptRecord)
{
	BYTE abMsg[516];
	BYTE *pbPos;
	int nLen;

	abMsg[0] = ptRecord->bCmd;
	abMsg[1] = ptRecord->bKind;
	abMsg[2] = ptRecord->field_02;
	pbPos = abMsg + 3;
	pbPos += SStrCopy((char *)pbPos, (const char *)ptRecord->abText, 256) + 1;
	if (ptRecord->szName)
		pbPos += SStrCopy((char *)pbPos, ptRecord->szName, 16) + 1;
	else
		*pbPos++ = '\0';
	*pbPos = '\0';
	nLen = pbPos - abMsg + 1;
	MsgSend(abMsg, nLen);
}
