/* The statement logic of HelpCalcCenteredX follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "D2Client.h"

static HCELFILE sghHelpBorder = {0};
static HCELFILE sghHelpWhiteBullet = {0};
static HCELFILE sghHelpYellowBullet = {0};
static BYTE sgbHelp1013d8f4 = 0;
static BOOL sgfHelpClose = 0;
static BOOL sgfHelpMenuWasOpen = 0;
static BOOL sgfHelpHintHeld = 0;
static BOOL sgfHelpHintOff = 0;
static DWORD sgdwHelpMenuSeen = -1;

#define HelpMsgX(ptMsg) ((int)(WORD)(ptMsg)->dwLParam)
#define HelpMsgY(ptMsg) ((int)((ptMsg)->dwLParam >> 16))

void __fastcall HelpLoadPictures(void)
{
	if (D2GfxGetResolution() == 2)
	{
		if (sghHelpBorder == NULL)
			sghHelpBorder = UILoadCel("Menu\\800helpborder");
		else
		{
			ArchiveFreeCel(sghHelpBorder);
			sghHelpBorder = NULL;
			sghHelpBorder = UILoadCel("Menu\\800helpborder");
		}
	}
	else
	{
		if (sghHelpBorder == NULL)
			sghHelpBorder = UILoadCel("Menu\\helpborder");
		else
		{
			ArchiveFreeCel(sghHelpBorder);
			sghHelpBorder = NULL;
			sghHelpBorder = UILoadCel("Menu\\helpborder");
		}
	}
	if (sghHelpWhiteBullet == NULL)
		sghHelpWhiteBullet = UILoadCel("Menu\\helpwhitebullet");
	if (sghHelpYellowBullet == NULL)
		sghHelpYellowBullet = UILoadCel("Menu\\helpyellowbullet");
}

int __fastcall HelpCalcCenteredX(DWORD dwString, int nX)
{
	Unicode wszText[100];

	Unicode::strcpy(wszText, StrGetStringByIndex(dwString));
	int nLeft = nX - D2WinFontGetTextWidth(wszText) / 2;
	return nLeft;
}

void __fastcall HelpDrawBackground(void)
{
	UIPartySetHintFrameColorBlack();
	GfxDrawRect(0, 0, gnScreenWidth, gnScreenHeight - 49, sgbHelp1013d8f4, 1);
}

#define HELP_TEXT(dwString, nX, nY) \
	D2WinFontDrawText(StrGetStringByIndex(dwString), nX, nY, 0, 0)

#define HELP_LINE(nX, nY1, nY2)                                     \
	{                                                               \
		D2GfxScaleDrawLine(nX, nY1, nX, nY2, 255, 255);             \
		D2GfxScaleDrawLine((nX) + 1, nY1, (nX) + 1, nY2, 255, 255); \
	}

void __fastcall HelpDrawBorder(void);
void __fastcall HelpDrawYellowBullets(void);
void __fastcall HelpDrawWhiteBullets(void);
void __fastcall HelpDrawTexts800(void);
static void __fastcall HelpDrawTexts(void);
void __fastcall HelpDrawCloseButton(void);

static void __fastcall HelpDrawBorder800(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpBorder;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 0, 512, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 66, 20, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 322, 20, -1, 5, 0);
	tCelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tCelContext, 535, 256, -1, 5, 0);
	tCelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tCelContext, 780, 256, -1, 5, 0);
	tCelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tCelContext, 780, 512, -1, 5, 0);
}

static void __fastcall HelpDrawWhiteBullets800(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpWhiteBullet;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 55, 535, -1, 5, 0);
	HELP_LINE(58, 486, 532);
	D2GfxScaleDrawCel(&tCelContext, 130, 564, -1, 5, 0);
	HELP_LINE(133, 445, 561);
	D2GfxScaleDrawCel(&tCelContext, 217, 575, -1, 5, 0);
	HELP_LINE(220, 375, 572);
	D2GfxScaleDrawCel(&tCelContext, 260, 585, -1, 5, 0);
	HELP_LINE(263, 526, 582);
	D2GfxScaleDrawCel(&tCelContext, 310, 585, -1, 5, 0);
	HELP_LINE(313, 486, 582);
	D2GfxScaleDrawCel(&tCelContext, 365, 565, -1, 5, 0);
	HELP_LINE(368, 525, 562);
	D2GfxScaleDrawCel(&tCelContext, 445, 540, -1, 5, 0);
	HELP_LINE(448, 451, 537);
	D2GfxScaleDrawCel(&tCelContext, 530, 569, -1, 5, 0);
	HELP_LINE(533, 525, 566);
	D2GfxScaleDrawCel(&tCelContext, 572, 575, -1, 5, 0);
	HELP_LINE(575, 375, 572);
	D2GfxScaleDrawCel(&tCelContext, 670, 564, -1, 5, 0);
	HELP_LINE(673, 445, 561);
	D2GfxScaleDrawCel(&tCelContext, 740, 535, -1, 5, 0);
	HELP_LINE(743, 486, 532);
}

void __fastcall HelpDrawScreen(void)
{
	if (UIGetState(21) == 0)
	{
		UIChangeState(21, 0, 0);
		sgfHelpMenuWasOpen = TRUE;
	}
	if (D2GfxGetResolution() == 2)
	{
		HelpDrawBorder800();
		HelpDrawCloseButton();
		HelpDrawYellowBullets();
		HelpDrawWhiteBullets800();
		HelpDrawTexts800();
	}
	else
	{
		HelpDrawBorder();
		HelpDrawCloseButton();
		HelpDrawYellowBullets();
		HelpDrawWhiteBullets();
		HelpDrawTexts();
	}
}

void __fastcall HelpDrawBorder(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpBorder;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 256, 256, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 0, gnScreenHeight - 48, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 256, gnScreenHeight - 48, -1, 5, 0);
	tCelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tCelContext, 320, 256, -1, 5, 0);
	tCelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tCelContext, 576, 256, -1, 5, 0);
	tCelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tCelContext, 320, gnScreenHeight - 48, -1, 5, 0);
	tCelContext.dwFrame = 7;
	D2GfxScaleDrawCel(&tCelContext, 576, gnScreenHeight - 48, -1, 5, 0);
}

void __fastcall HelpDrawYellowBullets(void)
{
	D2CELCONTEXT tCelContext;
	int nY;
	int i;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpYellowBullet;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	nY = 73;
	for (i = 8; i != 0; i--)
	{
		D2GfxScaleDrawCel(&tCelContext, 104, nY, -1, 5, 0);
		nY += 20;
	}
}

void __fastcall HelpDrawWhiteBullets(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpWhiteBullet;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 51, 414, -1, 5, 0);
	HELP_LINE(54, 365, 411);
	D2GfxScaleDrawCel(&tCelContext, 127, 444, -1, 5, 0);
	HELP_LINE(130, 325, 441);
	D2GfxScaleDrawCel(&tCelContext, 178, 464, -1, 5, 0);
	HELP_LINE(181, 405, 461);
	D2GfxScaleDrawCel(&tCelContext, 227, 464, -1, 5, 0);
	HELP_LINE(230, 365, 461);
	D2GfxScaleDrawCel(&tCelContext, 284, 445, -1, 5, 0);
	HELP_LINE(287, 405, 442);
	D2GfxScaleDrawCel(&tCelContext, 350, 415, -1, 5, 0);
	HELP_LINE(353, 325, 411);
	D2GfxScaleDrawCel(&tCelContext, 445, 450, -1, 5, 0);
	HELP_LINE(448, 405, 446);
	D2GfxScaleDrawCel(&tCelContext, 503, 445, -1, 5, 0);
	HELP_LINE(506, 325, 441);
	D2GfxScaleDrawCel(&tCelContext, 582, 415, -1, 5, 0);
	HELP_LINE(585, 365, 411);
}

/* FIT: inline size: the casts of the old import macros stay in this function; without them the compiler expands calls that 1.10 keeps, or the other way round */
void __fastcall HelpDrawTexts800(void)
{
	DWORD dwFont;
	int nX;

	D2WinFontDrawText(StrGetStringByIndex(4198), (DWORD)(HelpCalcCenteredX(4198, 380)), (DWORD)(17), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4144), (DWORD)(HelpCalcCenteredX(4144, 701)), (DWORD)(73), 0, 0);
	dwFont = D2WinFontSet(5);
	Unicode wszKey1[100];
	Unicode::sprintf(100, wszKey1, StrGetStringByIndex(4199), UICmdTblFormatKeyName(34, 1));
	D2WinFontDrawText((const Unicode *)(const WCHAR *)wszKey1, 117, 78, 0, 0);
	Unicode wszKey2[100];
	Unicode::sprintf(100, wszKey2, StrGetStringByIndex(4200), UICmdTblFormatKeyName(37, 1));
	D2WinFontDrawText((const Unicode *)(const WCHAR *)wszKey2, 117, 98, 0, 0);
	Unicode wszKey3[100];
	Unicode::sprintf(100, wszKey3, StrGetStringByIndex(4201), UICmdTblFormatKeyName(36, 1));
	D2WinFontDrawText((const Unicode *)(const WCHAR *)wszKey3, 117, 118, 0, 0);
	Unicode wszKey4[100];
	Unicode::sprintf(100, wszKey4, StrGetStringByIndex(4202), UICmdTblFormatKeyName(7, 1));
	D2WinFontDrawText((const Unicode *)(const WCHAR *)wszKey4, 117, 138, 0, 0);
	HELP_TEXT(4203, 117, 158);
	HELP_TEXT(4204, 117, 178);
	HELP_TEXT(4205, 117, 198);
	Unicode wszKey5[100];
	Unicode::sprintf(100, wszKey5, StrGetStringByIndex(4206), UICmdTblFormatKeyName(6, 1));
	D2WinFontDrawText((const Unicode *)(const WCHAR *)wszKey5, 117, 218, 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4207), (DWORD)(HelpCalcCenteredX(4207, 59)), (DWORD)(481), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4208), (DWORD)(HelpCalcCenteredX(4208, 134)), (DWORD)(410), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4209), (DWORD)(HelpCalcCenteredX(4209, 134)), (DWORD)(425), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4210), (DWORD)(HelpCalcCenteredX(4210, 134)), (DWORD)(440), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(3986), (DWORD)(HelpCalcCenteredX(3986, 222)), (DWORD)(375), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4212), (DWORD)(HelpCalcCenteredX(4212, 264)), (DWORD)(506), 0, 0);
	D2WinFontDrawText(STRW(4213), (DWORD)(HelpCalcCenteredX(4213, 264)), (DWORD)(521), 0, 0);
	D2WinFontDrawText(STRW(4214), (DWORD)(HelpCalcCenteredX(4214, 314)), (DWORD)(481), 0, 0);
	D2WinFontDrawText(STRW(4215), (DWORD)(HelpCalcCenteredX(4215, 369)), (DWORD)(505), 0, 0);
	D2WinFontDrawText(STRW(4216), (DWORD)(HelpCalcCenteredX(4216, 369)), (DWORD)(520), 0, 0);
	D2WinFontDrawText(STRW(4217), (DWORD)(HelpCalcCenteredX(4217, 449)), (DWORD)(401), 0, 0);
	D2WinFontDrawText(STRW(4218), (DWORD)(HelpCalcCenteredX(4218, 449)), (DWORD)(416), 0, 0);
	D2WinFontDrawText(STRW(4219), (DWORD)(HelpCalcCenteredX(4219, 449)), (DWORD)(431), 0, 0);
	D2WinFontDrawText(STRW(4220), (DWORD)(HelpCalcCenteredX(4220, 449)), (DWORD)(446), 0, 0);
	D2WinFontDrawText(STRW(4221), (DWORD)(HelpCalcCenteredX(4221, 534)), (DWORD)(520), 0, 0);
	D2WinFontDrawText(STRW(3987), (DWORD)(HelpCalcCenteredX(3987, 572)), (DWORD)(375), 0, 0);
	D2WinFontDrawText(STRW(4211), (DWORD)(HelpCalcCenteredX(4211, 674)), (DWORD)(410), 0, 0);
	nX = HelpCalcCenteredX(4209, 674);
	D2WinFontDrawText(STRW(4209), (DWORD)(nX), (DWORD)(425), 0, 0);
	nX = HelpCalcCenteredX(4210, 674);
	D2WinFontDrawText(STRW(4210), (DWORD)(nX), (DWORD)(440), 0, 0);
	nX = HelpCalcCenteredX(4222, 744);
	D2WinFontDrawText(STRW(4222), (DWORD)(nX), (DWORD)(481), 0, 0);
	D2WinFontSet(dwFont);
}

/* FIT: inline size: the casts of the old import macros stay in this function; without them the compiler expands calls that 1.10 keeps, or the other way round */
static void __fastcall HelpDrawTexts(void)
{
	DWORD dwFont;
	int nX;

	D2WinFontDrawText(StrGetStringByIndex(4198), (DWORD)(HelpCalcCenteredX(4198, 305)), (DWORD)(17), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4144), (DWORD)(HelpCalcCenteredX(4144, 541)), (DWORD)(73), 0, 0);
	dwFont = D2WinFontSet(5);
	Unicode wszKey1[100];
	Unicode::sprintf(100, wszKey1, StrGetStringByIndex(4199), UICmdTblFormatKeyName(34, 1));
	D2WinFontDrawText(wszKey1, 117, 78, 0, 0);
	Unicode wszKey2[100];
	Unicode::sprintf(100, wszKey2, StrGetStringByIndex(4200), UICmdTblFormatKeyName(37, 1));
	D2WinFontDrawText(wszKey2, 117, 98, 0, 0);
	Unicode wszKey3[100];
	Unicode::sprintf(100, wszKey3, StrGetStringByIndex(4201), UICmdTblFormatKeyName(36, 1));
	D2WinFontDrawText(wszKey3, 117, 118, 0, 0);
	Unicode wszKey4[100];
	Unicode::sprintf(100, wszKey4, StrGetStringByIndex(4202), UICmdTblFormatKeyName(7, 1));
	D2WinFontDrawText(wszKey4, 117, 138, 0, 0);
	HELP_TEXT(4203, 117, 158);
	HELP_TEXT(4204, 117, 178);
	HELP_TEXT(4205, 117, 198);
	Unicode wszKey5[100];
	Unicode::sprintf(100, wszKey5, StrGetStringByIndex(4206), UICmdTblFormatKeyName(6, 1));
	D2WinFontDrawText(wszKey5, 117, 218, 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4207), (DWORD)(HelpCalcCenteredX(4207, 55)), (DWORD)(360), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4208), (DWORD)(HelpCalcCenteredX(4208, 131)), (DWORD)(290), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4209), (DWORD)(HelpCalcCenteredX(4209, 131)), (DWORD)(305), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4210), (DWORD)(HelpCalcCenteredX(4210, 131)), (DWORD)(320), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4212), (DWORD)(HelpCalcCenteredX(4212, 182)), (DWORD)(385), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4213), (DWORD)(HelpCalcCenteredX(4213, 182)), (DWORD)(400), 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(4214), (DWORD)(HelpCalcCenteredX(4214, 231)), (DWORD)(360), 0, 0);
	D2WinFontDrawText(STRW(4215), (DWORD)(HelpCalcCenteredX(4215, 288)), (DWORD)(385), 0, 0);
	D2WinFontDrawText(STRW(4216), (DWORD)(HelpCalcCenteredX(4216, 288)), (DWORD)(400), 0, 0);
	D2WinFontDrawText(STRW(4217), (DWORD)(HelpCalcCenteredX(4217, 354)), (DWORD)(275), 0, 0);
	D2WinFontDrawText(STRW(4218), (DWORD)(HelpCalcCenteredX(4218, 354)), (DWORD)(290), 0, 0);
	D2WinFontDrawText(STRW(4219), (DWORD)(HelpCalcCenteredX(4219, 354)), (DWORD)(305), 0, 0);
	D2WinFontDrawText(STRW(4220), (DWORD)(HelpCalcCenteredX(4220, 354)), (DWORD)(320), 0, 0);
	D2WinFontDrawText(STRW(4221), (DWORD)(HelpCalcCenteredX(4221, 449)), (DWORD)(400), 0, 0);
	D2WinFontDrawText(STRW(4211), (DWORD)(HelpCalcCenteredX(4211, 507)), (DWORD)(290), 0, 0);
	D2WinFontDrawText(STRW(4209), (DWORD)(HelpCalcCenteredX(4209, 507)), (DWORD)(305), 0, 0);
	nX = HelpCalcCenteredX(4210, 507);
	D2WinFontDrawText(STRW(4210), (DWORD)(nX), (DWORD)(320), 0, 0);
	nX = HelpCalcCenteredX(4222, 586);
	D2WinFontDrawText(STRW(4222), (DWORD)(nX), (DWORD)(360), 0, 0);
	D2WinFontSet(dwFont);
}

void __fastcall HelpDrawCloseButton(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (sgfHelpClose != 0) + 10;
	if (D2GfxGetResolution() == 2)
		D2GfxScaleDrawCel(&tCelContext, 685, 56, -1, 5, 0);
	else
		D2GfxScaleDrawCel(&tCelContext, 525, 56, -1, 5, 0);
}

void __fastcall HelpFreePictures(void)
{
	if (sghHelpBorder != NULL)
	{
		ArchiveFreeCel(sghHelpBorder);
		sghHelpBorder = NULL;
	}
	if (sghHelpWhiteBullet != NULL)
	{
		ArchiveFreeCel(sghHelpWhiteBullet);
		sghHelpWhiteBullet = NULL;
	}
	if (sghHelpYellowBullet != NULL)
	{
		ArchiveFreeCel(sghHelpYellowBullet);
		sghHelpYellowBullet = NULL;
	}
}

void __stdcall HelpOnLButtonDown(_PARAMS *ptMsg)
{
	int nX = HelpMsgX(ptMsg);
	int nY = HelpMsgY(ptMsg);

	if (D2GfxGetResolution() == 2)
	{
		if (nX >= 685 && nX <= 717 && nY >= 24 && nY <= 56)
		{
			sgfHelpClose = TRUE;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (nX >= 525 && nX <= 557 && nY >= 24 && nY <= 56)
	{
		sgfHelpClose = TRUE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall HelpOnLButtonUp(_PARAMS *ptMsg)
{
	int nX = HelpMsgX(ptMsg);
	int nY = HelpMsgY(ptMsg);

	if (sgfHelpClose != FALSE)
	{
		if (D2GfxGetResolution() == 2)
		{
			if (nX >= 685 && nX <= 717 && nY >= 24 && nY <= 56)
			{
				UIChangeState(33, 2, 0);
				HelpCloseMenu();
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		}
		else if (nX >= 525 && nX <= 557 && nY >= 24 && nY <= 56)
		{
			UIChangeState(33, 2, 0);
			HelpCloseMenu();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	sgfHelpClose = FALSE;
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall HelpOnKeyClose(_PARAMS *ptMsg)
{
	UIChangeState(33, 1, 0);
	HelpCloseMenu();
}

void __stdcall HelpOnChar(_PARAMS *ptMsg)
{
}

void __fastcall HelpCloseMenu(void)
{
	if (sgfHelpMenuWasOpen != FALSE)
	{
		UIChangeState(21, 1, 0);
		sgfHelpMenuWasOpen = FALSE;
	}
}

void __fastcall HelpDrawHint(void)
{
	D2CELCONTEXT tCelContext;
	int nWidth;
	int i;

	if (UIGetState(4) != 0 || UIGetState(3) != 0 || UIGetState(1) != 0 || UIGetState(12) != 0 || UIGetState(23) != 0 || UIGetState(25) != 0)
	{
		sgfHelpHintOff = TRUE;
		return;
	}
	sgfHelpHintOff = FALSE;
	if (sgdwHelpMenuSeen == (DWORD)-1)
	{
		sgdwHelpMenuSeen = 0;
		SRegLoadValue("Diablo II", "Help Menu", 1, &sgdwHelpMenuSeen);
	}
	if (sgdwHelpMenuSeen == 0)
	{
		for (i = 0; i < 18; i++)
			((DWORD *)&tCelContext)[i] = 0;
		Unicode wszText[200];
		Unicode wszKey[30];
		Unicode::strcpy(wszText, StrGetStringByIndex(4177));
		if (UICmdTblFindKey(6, 1) != 65535)
		{
			for (i = 0; i < 15; i++)
				((DWORD *)wszKey)[i] = 0;
			Unicode::sprintf(30, wszKey, StrGetStringByIndex(4178), UICmdTblFormatKeyShortName(6, 1));
			Unicode::strcat(wszText, wszKey);
		}
		if (UICmdTblFindKey(6, 0) != 65535)
		{
			for (i = 0; i < 15; i++)
				((DWORD *)wszKey)[i] = 0;
			Unicode::sprintf(30, wszKey, StrGetStringByIndex(4178), UICmdTblFormatKeyShortName(6, 0));
			Unicode::strcat(wszText, wszKey);
		}
		nWidth = D2WinFontGetTextWidth(wszText);
		D2WinFontDrawText(wszText, gnScreenWidth - 58 - nWidth / 2, gnScreenHeight - 197, 0, 0);
		tCelContext.dwDirection = 0;
		tCelContext.hCelFile = sghLevelSocket;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 75, gnScreenHeight - 160, -1, 5, 0);
		tCelContext.hCelFile = sghLevelButton;
		tCelContext.dwFrame = sgfHelpHintHeld != 0;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 72, gnScreenHeight - 164, -1, 5, 0);
	}
	else
		UIChangeState(34, 1, 0);
}

BOOL HelpCursorOnHint(int nLeft, int nBottom) /* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	int nX = CursorGetX();
	int nY = CursorGetY();

	return nX >= nLeft && nX <= nLeft + 35 && nY >= nBottom - 36 && nY <= nBottom;
}

void __stdcall HelpHintOnLButtonDown(_PARAMS *ptMsg)
{
	if (sgfHelpHintOff == FALSE && HelpCursorOnHint(gnScreenWidth - 75, gnScreenHeight - 160) != FALSE)
	{
		sgfHelpHintHeld = TRUE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall HelpHintOnLButtonUp(_PARAMS *ptMsg)
{
	if (sgfHelpHintOff == FALSE && HelpCursorOnHint(gnScreenWidth - 75, gnScreenHeight - 160) != FALSE)
	{
		UIChangeState(34, 1, 0);
		UIChangeState(33, 2, 0);
		sgdwHelpMenuSeen = 1;
		SRegSaveValue("Diablo II", "Help Menu", 1, 1);
		sgfHelpHintHeld = FALSE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}
