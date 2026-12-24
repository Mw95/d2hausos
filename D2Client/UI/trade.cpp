#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Ui\\trade.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

static DIALOG *sghDialogWaitingForOther;
static Unicode sgwszTrade101433ec[16];
static DWORD sgdwTrade1014340c = 0;
static DWORD sgdwTrade10143410 = 0;
static BYTE sgbTrade10143414 = 0;
static DWORD sgdwTrade10143418 = 0;
static DWORD sgdwTrade1014341c = 0;
static DIALOG *sgpTrade10143420 = NULL;
static int sgnTrade10143424 = 0;
static BYTE sgbTrade10143428 = 0;
typedef DWORD T_sgdwTrade10143418;
static BOOL __fastcall UITradeOnAgreeOk(void);
static BOOL __fastcall UITradeOnAgreeCancel(void);
static BOOL __fastcall UITradeOnWaitingCancel(void);
void __fastcall UITradeSetStateNone(void)
{
	sgnTrade10143424 = 0;
	sgbTrade10143414 = 0;
}

void __fastcall UITradeCancel(void)
{
	UITradeCancelPanelClosed(0);
}

void __fastcall UITradeUpdateFrame(void)
{
	int nX;
	int nY;
	GAMEROOM *hRoom;

	nX = CursorGetX();
	nY = CursorGetY();
	if (sgnTrade10143424 > 2 && !UIIsNumberBoxOpen())
	{
		if (nX >= gnUiPanelX + 273 && nX <= gnUiPanelX + 307 && nY >= 168 - gnUiPanelY && nY <= 202 - gnUiPanelY)
			D2WinFontSetHoverText(StrGetStringByIndex(4131), gnUiPanelX + 239, 167 - gnUiPanelY, 0, 0);
		if (nX >= gnUiPanelX + 221 && nX <= gnUiPanelX + 255 && nY >= 383 - gnUiPanelY && nY <= 417 - gnUiPanelY)
			D2WinFontSetHoverText(StrGetStringByIndex(4131), gnUiPanelX + 187, 382 - gnUiPanelY, 0, 0);
		if (nX >= gnUiPanelX + 273 && nX <= gnUiPanelX + 307 && nY >= 383 - gnUiPanelY && nY <= 417 - gnUiPanelY)
			D2WinFontSetHoverText(StrGetStringByIndex(4130), gnUiPanelX + 263, 382 - gnUiPanelY, 0, 0);
	}
	if (UnitGetPlayer())
	{
		hRoom = UnitGetPathRoom(UnitGetPlayer());
		if (UnitTestNoControlUnitOrDead() || (hRoom && !DungeonLevelIsTown(DungeonRoomGetLevelId(hRoom))))
		{
			if (UIGetState(23))
			{
				MsgSendCommandThreeWords(79, 2, 0, 0);
				UIChangeState(23, 1, 0);
				UIInvClearTradeHold();
				UIInvCloseNPCTrade();
				sgnTrade10143424 = 0;
			}
			return;
		}
	}
	if (sgnTrade10143424 >= 3 && sgnTrade10143424 <= 6)
		return;
	if (!sgnTrade10143424)
		return;
	if (sgnTrade10143424 == 1)
	{
		if (sghDialogWaitingForOther)
			UIDialogDraw(sghDialogWaitingForOther);
		return;
	}
	if (sgnTrade10143424 == 2 && sgpTrade10143420)
		UIDialogDraw(sgpTrade10143420);
}

void __fastcall UITradeSetPanelOpened(void)
{
	sgbTrade10143428 = 1;
	sgdwTrade10143410 = 0;
	sgdwTrade10143418 = 0;
}

void __fastcall UITradeCancelPanelClosed(DWORD dwArg1)
{
	sgbTrade10143428 = 0;
	if (sghDialogWaitingForOther)
	{
		UIDialogDestroy(sghDialogWaitingForOther);
		sghDialogWaitingForOther = NULL;
	}
	if (sgpTrade10143420)
	{
		UIDialogDestroy(sgpTrade10143420);
		sgpTrade10143420 = NULL;
	}
	if (sgnTrade10143424 == 7)
	{
		return;
	}
	if (UIGetState(23))
	{
		UIChangeState(23, 1, 0);
		UIInvClearTradeHold();
		UIInvCloseNPCTrade();
		if (!UnitTestNoControlUnitOrDead() && dwArg1)
		{
			UIChangeState(1, 2, 0);
		}
		if (UIGetState(5))
		{
			UIChangeState(5, 1, 0);
		}
	}
	if (sgnTrade10143424)
	{
		MsgSendCommandThreeWords(79, 2, 0, 0);
		sgnTrade10143424 = 0;
	}
}

BOOL __fastcall UITradeTestWaiting(void)
{
	return sgnTrade10143424 == 1 || sgnTrade10143424 == 2;
}

BOOL __fastcall UITradeIsPanelClosed(void)
{
	return !sgbTrade10143428;
}

void __fastcall UITradeGiveUp(void)
{
	MsgSendCommandThreeWords(79, 2, 0, 0);
	if (sgnTrade10143424 == 7)
		return;
	sgbTrade10143414 = 1;
	sgdwTrade1014340c = GetTickCount();
	sgnTrade10143424 = 7;
}

void __fastcall UITradeOnServerEvent(BYTE *pbCmd)
{
	UNIT *ptOther;
	INVENTORY *hInventory;
	DWORD dwGold;
	int nState;

	switch (pbCmd[1])
	{
	case 21:
		UIInvOpenCube();
		return;
	case 16:
		UIInvOpenBank();
		return;
	case 17:
		UIInvCloseBankQuiet();
		return;
	case 12:
		sgnTrade10143424 = 0;
		UITradeCancel();
		return;
	case 13:
		sgnTrade10143424 = 0;
		UITradeCancelPanelClosed(1);
		return;
	case 0:
		if (!sgnTrade10143424)
		{
			if (!UIGetState(23))
			{
				if (!UIChangeState(23, 0, 0))
				{
					UITradeGiveUp();
					return;
				}
				UIInvClearTradeHold();
				sgdwTrade1014340c = -1;
			}
			sgnTrade10143424 = 1;
#line 317
			D2ASSERT(sghDialogWaitingForOther == NULL);
			sghDialogWaitingForOther = UIDialogCreateWithFrame(320, 100, UITradeOnWaitingCancel, UITradeOnWaitingCancel, 0, 1, 1, 0, 0, 0, 1);
			UIDialogSetHighlightMode(sghDialogWaitingForOther, 1);
			UIDialogAddLine(sghDialogWaitingForOther, StrGetStringByIndex(4043), 15, 0, 0, 1, NULL, 0);
			UIDialogAddLine(sghDialogWaitingForOther, StrGetStringByIndex(3400), 15, 0, 0, 1, UITradeOnWaitingCancel, 1);
			UIDialogSetHighlightLine(sghDialogWaitingForOther, -1);
			UIInvOpenTrade(0);
			return;
		}
		else
		{
			UITradeGiveUp();
			ErrorManagerLog("waiting for query response mode:%d at line %d of file %s\n", sgnTrade10143424,
#line 424
				__LINE__, D2_THIS_FILE);
		}
		return;
	case 9:
		UnitSndPlayPlayerEvent(UnitGetPlayer(), 23);
		return;
	case 10:
		ptOther = UnitGetFromId(sgdwTrade1014341c, 0);
		if (ptOther)
			UnitSndPlayPlayerEvent(ptOther, 23);
		return;
	case 1:
		if (!sgnTrade10143424)
		{
			hInventory = UnitGetPlayer()->ptInventory;
			if (INVENTORYGetCursorItem(hInventory))
			{
				MsgSendCommandThreeWords(79, 2, 0, 0);
				return;
			}
			if (UIDialogGetCount())
			{
				MsgSendCommandThreeWords(79, 2, 0, 0);
				return;
			}
			if (!sgpTrade10143420)
			{
				sgpTrade10143420 = UIDialogCreateWithFrame(320, 100, UITradeOnAgreeCancel, UITradeOnAgreeCancel, 0, 1, 1, 0, 0, 0, 1);
				UIDialogSetHighlightMode(sgpTrade10143420, 1);
				UIDialogAddLine(sgpTrade10143420, StrGetStringByIndex(4042), 15, 0, 0, 1, NULL, 0);
				UIDialogAddLine(sgpTrade10143420, StrGetStringByIndex(3401), 15, 0, 0, 1, UITradeOnAgreeOk, 1);
				UIDialogAddLine(sgpTrade10143420, StrGetStringByIndex(3400), 15, 0, 0, 1, UITradeOnAgreeCancel, 1);
				UIDialogSetHighlightLine(sgpTrade10143420, -1);
				if (UIGetState(5))
				{
					MsgSendCommandThreeWords(79, 2, 0, 0);
					return;
				}
				if (!UIGetState(23))
				{
					if (!UIChangeState(23, 0, 0))
					{
						UITradeGiveUp();
						return;
					}
					sgdwTrade1014340c = -1;
				}
				sgnTrade10143424 = 2;
				UIInvOpenTrade(0);
				return;
			}
			MsgSendCommandThreeWords(79, 2, 0, 0);
			return;
		}
		else
		{
			UITradeGiveUp();
#line 480
			ErrorManagerLog(" mode:%d at line %d of file %s\n", sgnTrade10143424, __LINE__, D2_THIS_FILE);
		}
		return;
	case 2:
		UIInvSetTradeStates(0, 0);
		UITradeCancel();
		return;
	case 5:
		if (!UIGetStateUnchecked(23))
			return;
		sgdwTrade1014340c = -1;
		UIInvOpenTrade(1);
		switch (sgnTrade10143424)
		{
		case 3:
			sgnTrade10143424 = 5;
			UIInvSetTradeStates(0, 1);
			return;
		case 4:
			sgnTrade10143424 = 6;
			UIInvSetTradeStates(1, 1);
			return;
		case 5:
			UIInvSetTradeStates(0, 1);
			ErrorManagerLog("other ready mode %d recvd%d at line %d of file %s\n", sgnTrade10143424,
				pbCmd[1],
#line 509
				__LINE__, D2_THIS_FILE);
			return;
		case 6:
			ErrorManagerLog("other ready mode %d recvd %d at line %d of file %s\n", sgnTrade10143424, pbCmd[1],
#line 512
				__LINE__, D2_THIS_FILE);
			return;
		case 7:
			return;
		default:
			UITradeGiveUp();
			ErrorManagerLog("other ready mode %d recvd %d at line %d of file %s\n", sgnTrade10143424, pbCmd[1],
#line 516
				__LINE__, D2_THIS_FILE);
			return;
		}
	case 6:
		if (!UIGetStateUnchecked(23))
			return;
		dwGold = sgdwTrade10143418;
		MsgSendCommandThreeWords(79, 8, (WORD)(dwGold >> 16), (WORD)dwGold);
		sgdwTrade1014340c = -1;
		UIInvOpenTrade(1);
		nState = sgnTrade10143424;
		switch (nState)
		{
		case 7:
			sgnTrade10143424 = 3;
			UIInvSetTradeStates(0, 0);
			return;
		case 3:
			UIInvSetTradeStates(0, 0);
			return;
		case 4:
		case 5:
		case 6:
			UIInvSetTradeStates(0, 0);
			sgnTrade10143424 = 3;
			return;
		case 1:
			sgdwTrade10143410 = 0;
			UIInvSetTradeStates(0, 0);
			sgnTrade10143424 = 3;
			if (sghDialogWaitingForOther)
			{
				UIDialogDestroy(sghDialogWaitingForOther);
				sghDialogWaitingForOther = NULL;
			}
			return;
		default:
			UITradeGiveUp();
			ErrorManagerLog("other not ready state %d recvd %d at line %d of file %s\n", sgnTrade10143424, pbCmd[1],
#line 562
				__LINE__, D2_THIS_FILE);
			return;
		}
	case 14:
		UIInvSetTradeHold();
		return;
	case 15:
		UIInvClearTradeHold();
		return;
	default:
		return;
	}
}

static BOOL __fastcall UITradeOnAgreeOk(void)
{
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	UIDialogDestroy(sgpTrade10143420);
	sgpTrade10143420 = NULL;
	sgnTrade10143424 = 3;
	MsgSendCommandThreeWords(79, 3, 0, 0);
	return 1;
}

static BOOL __fastcall UITradeOnAgreeCancel(void)
{
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	UIDialogDestroy(sgpTrade10143420);
	sgpTrade10143420 = NULL;
	sgnTrade10143424 = 7;
	MsgSendCommandThreeWords(79, 2, 0, 0);
	sgdwTrade1014340c = GetTickCount();
	return 1;
}

static BOOL __fastcall UITradeOnWaitingCancel(void)
{
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	UIDialogDestroy(sghDialogWaitingForOther);
	sghDialogWaitingForOther = NULL;
	sgnTrade10143424 = 7;
	sgdwTrade1014340c = GetTickCount();
	MsgSendCommandThreeWords(79, 2, 0, 0);
	return 1;
}

void __fastcall UITradeOnPartnerName(BYTE *pbCmd)
{
	char szName[16];

	memcpy(szName, pbCmd + 1, 16);
	szName[15] = 0;
	Unicode::win2Unicode(sgwszTrade101433ec, szName, 16);
	sgdwTrade1014341c = *(const DWORD *)(pbCmd + 17);
}

const Unicode * __fastcall UITradeGetPartnerName(void)
{
	return sgwszTrade101433ec;
}

void __fastcall UITradeAccept(DWORD dwArg)
{
	DWORD dwGold;

	dwGold = sgdwTrade10143418;
	sgnTrade10143424 = 7;
	MsgSendCommandThreeWords(79, 4, (WORD)(dwGold >> 16), (WORD)dwGold);
	sgdwTrade1014340c = -1;
}

void __fastcall UITradeWithdrawAccept(void)
{
	MsgSendCommandThreeWords(79, 7, 0, 0);
	sgnTrade10143424 = 3;
}

void __fastcall UITradeSetGoldOffered(DWORD dwValue, BYTE bWhich)
{
	if (bWhich)
		sgdwTrade10143418 = dwValue;
	else
		sgdwTrade10143410 = dwValue;
}

int __fastcall UITradeGetPartnerGold(void)
{
	return sgdwTrade10143410;
}

int __fastcall UITradeGetOwnGold(void)
{
	return sgdwTrade10143418;
}

union TRADEGOLD
{
	DWORD		dw;
	WORD		aw[2];
};

void __fastcall UITradeChangeGoldOffer(DWORD dwOffer)
{
	TRADEGOLD tOffer, tGold;

	tOffer.dw = dwOffer;
	if (sgnTrade10143424 == 4 || sgnTrade10143424 == 5 || sgnTrade10143424 == 6)
	{
		MsgSendCommandThreeWords(79, 7, 0, 0);
		sgnTrade10143424 = 3;
		return;
	}
	tGold.dw = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
	if (tOffer.dw >= tGold.dw)
	{
		sgdwTrade10143418 = tGold.dw;
		MsgSendCommandThreeWords(79, 8, tGold.aw[1], tGold.aw[0]);
		return;
	}
	sgdwTrade10143418 = tOffer.dw;
	MsgSendCommandThreeWords(79, 8, tOffer.aw[1], tOffer.aw[0]);
}

BOOL __fastcall UITradeUpdateGiveUpTimeout(void)
{
	if (!(sgnTrade10143424 != 7))
	{
		if (sgdwTrade1014340c != -1 && GetTickCount() > sgdwTrade1014340c + 30000)
		{
			UIInvClearModeAndPoint();
			sgnTrade10143424 = 0;
			UITradeCancel();
			MsgSendEndGameAndLeave();
			ClientSetExitOnReturn(0);
			GameSetLeaveSent(1);
			GameSetLeave(); }
		return 1; }
	return 0;
}
