#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\useitem.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"
#include "D2Lang.imports.h"
typedef int UseItemPad01; typedef int UseItemPad02; typedef int UseItemPad03; typedef int UseItemPad04; typedef int UseItemPad05; typedef int UseItemPad06; typedef int UseItemPad07; typedef int UseItemPad08; typedef int UseItemPad09; typedef int UseItemPad10; typedef int UseItemPad11; typedef int UseItemPad12; typedef int UseItemPad13; typedef int UseItemPad14; typedef int UseItemPad15; typedef int UseItemPad16; typedef int UseItemPad17; typedef int UseItemPad18; typedef int UseItemPad19; typedef int UseItemPad20; typedef int UseItemPad21; typedef int UseItemPad22; typedef int UseItemPad23; typedef int UseItemPad24;
#pragma pack(push, 1)

struct USEITEMBUTTON
{
 	WORD		wString;
 	int			nHintX;
 	int			nHintY;
 	int			nX;
 	int			nY;
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
 	DWORD		dwFrame;
 	BYTE		fPressed;
 	BYTE		fHeld;
};

#pragma pack(pop)

static USEITEMBUTTON sgatUseItemButtons[2] =
{
	{ 4017, 122, 256, 122, 256, 122, 154, 224, 256, 16 },
	{ 4143, 177, 256, 177, 256, 177, 209, 224, 256, 10 },
};
static int sgnUseItemRecords = 2;
static DWORD sgdwUseItemMode = 0;
static DWORD sgdwUseItem1014391c = 0;
static DWORD sgdwUseItem10143920 = 0;
static DWORD sgdwUseItem10143924 = 0;
static DWORD sgdwUseItemItem = 0;
static DIALOG *sghUseItemDialog = 0;
static DWORD sgdwUseItem10143930 = 0;
static DWORD sgadwUseItemUnused10143934[2] = { 0 };
static HCELFILE sghUseItemUpgrade = { 0 };
static HCELFILE sghUseItemHoradric = { 0 };
static BYTE sgbUseItemUnused10143944 = 0;

void __stdcall UIUseItemOnMouseUp(_PARAMS *ptMsg);
void __stdcall UIUseItemOnMouseDown(_PARAMS *ptMsg);
void __stdcall UIUseItemOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIUseItemOnKeyClose(_PARAMS *ptMsg);
void __stdcall UIUseItemOnChar(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatUseItemHandlers[8] =
{
	{ 0, WM_LBUTTONUP, UIUseItemOnMouseUp },
	{ 0, WM_LBUTTONDOWN, UIUseItemOnMouseDown },
	{ 0, WM_RBUTTONDOWN, UIUseItemOnMouseDown },
	{ 0, WM_RBUTTONUP, UIUseItemOnMouseUp },
	{ 0, WM_MOUSEMOVE, UIUseItemOnMouseMove },
	{ 3, VK_ESCAPE, UIUseItemOnKeyClose },
	{ 3, VK_SPACE, UIUseItemOnKeyClose },
	{ 0, WM_CHAR, UIUseItemOnChar },
};

static BOOL __fastcall UIUseItemReleaseButtons(int nX, int nY);
static BOOL __fastcall UIUseItemOnDialogAnswer(void);
void __fastcall UIUseItemPressButtons(int nX, int nY);
extern void __fastcall UIUseItemToggleItem(UNIT *hItem);
void __fastcall UIUseItemDrawContents(void);
void __fastcall UIUseItemOpenPanel(void);
DWORD __fastcall UINPCMenuGetNpcClass(void);

void __fastcall UIUseItemInit(void)
{
	USEITEMBUTTON *ptButton;
	int nCount;

	sgdwUseItem1014391c = 0;
	sgdwUseItem10143924 = 0;
	sgdwUseItem10143920 = 0;
	sgdwUseItem10143930 = 0;
	sghUseItemUpgrade = UILoadCel("menu\\upgrade");
	sghUseItemHoradric = UILoadCel("menu\\horadricback");
	nCount = sgnUseItemRecords;
	if (nCount <= 0)
		return;
	ptButton = sgatUseItemButtons;
	do
	{
		ptButton->fHeld = 0;
		ptButton->fPressed = 0;
		ptButton++;
	} while (--nCount);
}

static __inline UNIT *UIUseItemGetCursorItem(void)
{
	UNIT *ptPlayer;

	DWORD dwInv;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		dwInv = ptPlayer->ptInventory;
		return (UNIT *)D2CommonINVENTORYGetCursorItem(dwInv);
	}
	return NULL;
}

void __fastcall UIUseItemShutdown(void)
{
	UNIT *hItem;
	DWORD dwInv;

	if (sgdwUseItem1014391c)
	{
		sgdwUseItem1014391c = 0;
		hItem = UIUseItemGetCursorItem();
		UIUseItemToggleItem(hItem);
		WndProcUnregister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
		if (sghUseItemDialog)
		{
			UIDialogDestroy(sghUseItemDialog);
			sghUseItemDialog = NULL;
		}
		UIChangeState(14, 1, 0);
		SelectSetNoSelectRect(NULL);
	}
	if (sghUseItemUpgrade)
	{
		ArchiveFreeCel(sghUseItemUpgrade);
		sghUseItemUpgrade = NULL;
	}
	if (sghUseItemHoradric)
	{
		ArchiveFreeCel(sghUseItemHoradric);
		sghUseItemHoradric = NULL;
	}
}

void __stdcall UIUseItemOnMouseMove(_PARAMS *ptMsg)
{
	D2WinFontSetHoverText(0, -1, -1, 0, 0);
	UIPanelTestPointOnBelt(ptMsg);
	if (sgdwUseItem1014391c == 1)
		UIInvPassMouseMove(ptMsg);
}

void __fastcall UIUseItemCancel(void)
{
	DWORD dwInv;

	if (sgdwUseItem1014391c == 3)
		return;
	if (sgdwUseItem1014391c == 2)
	{
		CursorSetHeldItem(UIUseItemGetCursorItem());
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	if (!sgdwUseItemMode)
		MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
	else
		UINPCMenuEndInteractionCopy();
	sgdwUseItem1014391c = 0;
	UIUseItemToggleItem(UIUseItemGetCursorItem());
	WndProcUnregister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
	SelectSetNoSelectRect(NULL);
}

void __stdcall UIUseItemOnMouseUp(_PARAMS *ptMsg)
{
	int nX, nY;
	WORD wX;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
	wX = (WORD)ptMsg->dwLParam;
	nX = wX;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgdwUseItem1014391c == 2)
	{
		if (UIUseItemReleaseButtons(nX, nY))
			return;
		if (!UIInvPressCloseButton(ptMsg))
			return;
		UIUseItemCancel();
		return;
	}
	if (UIInvPassLButtonUp(ptMsg))
		return;
	UIUseItemReleaseButtons(nX, nY);
}

static BOOL __fastcall UIUseItemReleaseButtons(int nX, int nY)
{
	BOOL fActed;
	DWORD dwMode;
	int i;

	fActed = FALSE;
	for (i = 0; i < sgnUseItemRecords; i++)
	{
		if (sgatUseItemButtons[i].fHeld && nX >= sgatUseItemButtons[i].nLeft && nX <= sgatUseItemButtons[i].nRight && nY >= sgatUseItemButtons[i].nTop && nY <= sgatUseItemButtons[i].nBottom)
		{
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			if (i == 0)
			{
				if (sgdwUseItem1014391c == 2)
				{
					SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
					sghUseItemDialog = UIDialogCreateWithFrame(150, 130, UIUseItemOnDialogAnswer, 0, 1, 0, 1, 0, 0, 0, 1);
					UIDialogSetHighlightMode(sghUseItemDialog, 0);
					UIDialogAddLine(sghUseItemDialog, (const WCHAR *)D2LangStrGetStringByIndex(3353), 15, 0, 0, 1, NULL, 0);
					dwMode = sgdwUseItemMode;
					sgdwUseItem1014391c = 3;
					if (dwMode == 0)
						MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, sgdwUseItemItem, 3);
					else
						UINPCMenuSendImbueItem(sgdwUseItemItem);
				}
				fActed = TRUE;
			}
			else
			{
				UIUseItemCancel();
				fActed = TRUE;
			}
		}
	}
	for (i = 0; i < sgnUseItemRecords; i++)
	{
		sgatUseItemButtons[i].fHeld = 0;
		sgatUseItemButtons[i].fPressed = 0;
	}
	return fActed;
}

#line 251
static BOOL __fastcall UIUseItemOnDialogAnswer(void)
{
	return FALSE;
}

void __fastcall UIUseItemPressButtons(int nX, int nY)
{
	int nCount;
	int i;

	nCount = sgnUseItemRecords;
	for (i = 0; i < nCount; i++)
	{
		sgatUseItemButtons[i].fHeld = 0;
		sgatUseItemButtons[i].fPressed = 0;
	}
	for (i = 0; i < sgnUseItemRecords; i++)
	{
		if (nX >= sgatUseItemButtons[i].nLeft && nX <= sgatUseItemButtons[i].nRight && nY >= sgatUseItemButtons[i].nTop && nY <= sgatUseItemButtons[i].nBottom)
		{
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			sgatUseItemButtons[i].fHeld = 1;
			sgatUseItemButtons[i].fPressed = 1;
		}
	}
}

void __stdcall UIUseItemOnMouseDown(_PARAMS *ptMsg)
{
	DWORD dwInv;
	UNIT *hItem;
	const ITEMSTXT *ptItemTxt;
	int nX, nY;
	WORD wX;

	nY = (int)(ptMsg->dwLParam >> 16);
	wX = (WORD)ptMsg->dwLParam;
	nX = wX;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
	if (GetTickCount() - sgdwUseItem10143930 < 400)
		return;
	sgdwUseItem10143930 = GetTickCount();
	if (sgdwUseItem1014391c == 1)
	{
		if (UIInvPassLButtonDown(ptMsg))
			return;
		UIUseItemPressButtons(nX, nY);
	}
	else if (sgdwUseItem1014391c == 2)
	{
		if (UIInvPressCloseButton(ptMsg))
			return;
		UIUseItemPressButtons(nX, nY);
	}
	hItem = UIUseItemGetCursorItem();
	if (!hItem)
		return;
	ptItemTxt = (const ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!(sgdwUseItemMode == 1 && D2CommonITEMSTestModifiable(hItem) == 1 && UINPCMenuGetNpcClass() == 154) && !(sgdwUseItemMode == 1 && D2CommonITEMSTestSocketable(hItem) == 1 && UINPCMenuGetNpcClass() == 511) && !(sgdwUseItemMode == 1 && D2CommonITEMSTestNameable(hItem) == 1 && UINPCMenuGetNpcClass() == 512))
	{
		if (sgdwUseItemMode != 0 || ptItemTxt->code != 544502632)
		{
			SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
			return;
		}
	}
	if (nX < 123 || nX > 211 || nY < 106 || nY > 220)
		return;
	UIUseItemToggleItem(hItem);
}

void __stdcall UIUseItemOnKeyClose(_PARAMS *ptMsg)
{
	DWORD dwInv;
	UNIT *hItem;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
	if (sgdwUseItem1014391c != 1)
	{
		if (sgdwUseItem1014391c != 2)
			return;
		CursorSetHeldItem(UIUseItemGetCursorItem());
	}
	if (sgdwUseItemMode == 0)
		MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
	else
		UINPCMenuEndInteractionCopy();
	sgdwUseItem1014391c = 0;
	hItem = UIUseItemGetCursorItem();
	UIUseItemToggleItem(hItem);
	WndProcUnregister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
	SelectSetNoSelectRect(NULL);
}

#line 244
void __stdcall UIUseItemOnChar(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
}

#line 355
void __fastcall UIUseItemDrawPanel(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwInv;
	UNIT *hItem;
	int nTop;
	int i;

	if (sgdwUseItem1014391c)
	{
		if (UnitTestNoControlUnitOrDead())
		{
			sgdwUseItem1014391c = 0;
			hItem = UIUseItemGetCursorItem();
			UIUseItemToggleItem(hItem);
			WndProcUnregister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
			if (sghUseItemDialog)
			{
				UIDialogDestroy(sghUseItemDialog);
				sghUseItemDialog = NULL;
			}
			UIChangeState(14, 1, 0);
			SelectSetNoSelectRect(NULL);
			return;
		}
		UIUseItemDrawContents();
		if (sgdwUseItem1014391c != 2)
			return;
		{
			DWORD dwCel, dwWidth, dwHeight;

			hItem = UnitGetFromId(sgdwUseItemItem, 4);
			if (!hItem)
				return;
			for (i = 0; i < (int)(sizeof tCelContext / sizeof(DWORD)); i++)
				((DWORD *)&tCelContext)[i] = 0;
			if (!GFXUTILUnitGetCelContext(&tCelContext, hItem, 0, 0, 0, &dwCel, 1, (DWORD)-1))
				return;
			if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
				return;
#line 763
			D2ASSERT(tCelContext.hCel);
			GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
			D2CommonUnitSetMode(hItem, 0);
			nTop = 0;
			if (dwHeight < 112)
				nTop = (int)((114 - dwHeight) >> 1);
			GfxItemDrawInPanel(hItem, (int)(167 - (dwWidth >> 1)), nTop + 106);
			D2CommonUnitSetMode(hItem, 4);
			return;
		}
	}
#line 792
	D2ASSERT(0);
}

void __fastcall UIUseItemDrawContents(void)
{
	D2CELCONTEXT tCelContext;
	USEITEMBUTTON *ptButton;
	D2WINFONTLINE *ptLine;
	D2WINFONTLINE *ptNext;
	const WCHAR *pwszText;
	WORD wString;
	DWORD dwFont;
	int nWidth, nLineY;
	int i;
	int nX, nY;

	dwFont = D2WinFontSet(1);
	if (sgdwUseItemMode == 1 || sgdwUseItemMode == 0)
	{
		for (i = 0; i < (int)(sizeof tCelContext / sizeof(DWORD)); i++)
			((DWORD *)&tCelContext)[i] = 0;
		tCelContext.dwDirection = 0;
		if (sgdwUseItemMode == 0)
			tCelContext.hCelFile = sghUseItemHoradric;
		else
			tCelContext.hCelFile = sghUseItemUpgrade;
		tCelContext.dwFrame = 0;
		D2gfxScaleDrawCel(&tCelContext, 105, 270, -1, 5, 0);
		tCelContext.hCelFile = UILoadBuySellFile();
		for (i = 0; i < sgnUseItemRecords; i++)
		{
			ptButton = &sgatUseItemButtons[i];
			tCelContext.dwFrame = (ptButton->fPressed != 0) + ptButton->dwFrame;
			D2gfxScaleDrawCel(&tCelContext, ptButton->nX, ptButton->nY, -1, 5, 0);
		}
		nX = CursorGetX();
		nY = CursorGetY();
		if (nX < 320 && nY < gnScreenHeight - 48)
		{
			for (i = 0; i < sgnUseItemRecords; i++)
			{
				ptButton = &sgatUseItemButtons[i];
				if (nX < ptButton->nLeft || nX > ptButton->nRight || nY < ptButton->nTop || nY > ptButton->nBottom)
					continue;
				wString = ptButton->wString;
				if (wString == 4017)
				{
					if (sgdwUseItemMode == 0)
						wString = 3401;
					if (UINPCMenuGetNpcClass() == 511)
						wString = 22748;
					else if (UINPCMenuGetNpcClass() == 512)
						wString = 22749;
				}
				pwszText = (const WCHAR *)D2LangStrGetStringByIndex(wString);
				nWidth = D2WinFontGetTextWidth(pwszText);
				GfxDrawRect(ptButton->nHintX - nWidth / 2 + 10, ptButton->nHintY - (int)D2WinFontGetHeight() - 42, nWidth + 12, (int)D2WinFontGetHeight() + 6, 0, 2);
				D2WinFontDrawText(pwszText, ptButton->nHintX - nWidth / 2 + 16, ptButton->nHintY - 38, 0, 0);
			}
		}
		if (sgdwUseItemMode == 1)
		{
			DWORD dwLines;
			WORD wText;

			wText = 10076;
			if (UINPCMenuGetNpcClass() == 511)
				wText = 22750;
			else if (UINPCMenuGetNpcClass() == 512)
				wText = 22747;
			pwszText = (const WCHAR *)D2LangStrGetStringByIndex(wText);
			ptLine = D2WinFontBreakText(pwszText, &dwLines, 300);
			if (ptLine)
			{
				nLineY = 30;
				do
				{
					nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
					D2WinFontDrawText(ptLine->pwszText, 160 - nWidth / 2, nLineY, 4, 0);
					ptNext = ptLine->ptNext;
#line 705
					D2FREE2(ptLine->pwszText);
#line 706
					D2FREE2(ptLine);
					nLineY += 20;
					ptLine = ptNext;
				} while (ptLine);
			}
		}
	}
	if (sghUseItemDialog)
		UIDialogDraw(sghUseItemDialog);
	D2WinFontSet(dwFont);
}

extern void UIUseItemDropDialog(void);   __inline void UIUseItemDropDialog(void)
{
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
}

static void UIUseItemClosePanel(void)
{
	DWORD dwInv;
	UNIT *hItem;

	sgdwUseItem1014391c = 0;
	hItem = UIUseItemGetCursorItem();
	UIUseItemToggleItem(hItem);
	WndProcUnregister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
	SelectSetNoSelectRect(NULL);
}

void __fastcall UIUseItemOnServerState(SCMD_51 *ptCmd)
{
	DWORD dwInv;

	switch (ptCmd->bKind)
	{
	case 0:
		sgdwUseItemMode = 0;
		sgdwUseItem10143924 = ptCmd->dwObjectId;
		UIUseItemOpenPanel();
		return;
	case 1:
		UIUseItemClosePanel();
		return;
	case 4:
		sgdwUseItem1014391c = 2;
		UIUseItemDropDialog();
		return;
	case 5:
		dwInv = UnitGetPlayer()->ptInventory;
		D2CommonINVENTORYSetCursorItem(dwInv, 0);
		if (ptCmd->bResult)
			SoundInstCreateOrReuse(5, NULL, 0, 0, 0);
		else
			SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
		UIUseItemClosePanel();
		return;
	case 6:
	case 7:
		UIUseItemClosePanel();
		UINPCMenuEndInteraction();
		return;
	default:
#line 847
		D2ASSERT(0);
	}
}

__inline void __fastcall UIUseItemToggleItem(UNIT *hItem)
{
	if (sgdwUseItem1014391c == 1)
	{
		sgdwUseItem1014391c = 2;
		CursorSetHeldItem(NULL);
		if (hItem)
		{
			sgdwUseItemItem = hItem->dwId;
			SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		}
		return;
	}
	if (sgdwUseItem1014391c == 2)
	{
		sgdwUseItem1014391c = 1;
		sgdwUseItemItem = 0;
		if (hItem)
			CursorSetHeldItem(hItem);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
}

#line 244

#line 874
void __fastcall UIUseItemOpenPanel(void)
{
	RECT tRect;
	UNIT *hItem;

	UICloseOpenPanels(0, 0);
	sgdwUseItem1014391c = 1;
	sgdwUseItem10143930 = GetTickCount();
	WndProcRegister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
	UIInvSetUseItemMode();
	if (!UIChangeState(14, 0, 0))
	{
		if (sgdwUseItemMode == 0)
			MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
		else
			UINPCMenuEndInteractionCopy();
		sgdwUseItem1014391c = 0;
		hItem = UIUseItemGetCursorItem();
		UIUseItemToggleItem(hItem);
		WndProcUnregister(D2gfxWindowGetHandle(), sgatUseItemHandlers, 8);
		if (sghUseItemDialog)
		{
			UIDialogDestroy(sghUseItemDialog);
			sghUseItemDialog = NULL;
		}
		UIChangeState(14, 1, 0);
		SelectSetNoSelectRect(NULL);
		return;
	}
	GameButtonsRelease();
	tRect.top = 91;
	tRect.left = 107;
	tRect.bottom = 278;
	tRect.right = 222;
	SelectSetNoSelectRect(&tRect);
}

#line 918
void __fastcall UIUseItemNothing(void)
{
}

#line 911
void __fastcall UIUseItemOpenFromNpcMenu(DWORD dwArg)
{
	sgdwUseItemMode = 1;
	sgdwUseItem10143920 = dwArg;
	UIUseItemOpenPanel();
}
