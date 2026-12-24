/* The statement logic of the account and mail pages follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "D2Launch.h"

static DWORD sgadwBNetUnused[9] = {0}; /* STAND-IN: dead data: 1.10 0x6fa3b814-0x6fa3b837, 36 bytes of .bss nothing references: all zero, so no strings and no table; 44 bytes in 1.04b - 1.09d, none in 1.03, no clear place in 1.14d. At the end of BNet.cpp it gives the same file; 1.10 beta 1 still has BNetConnect and BNetError there but not these bytes, so rather here or in the eighth file */
static void *sgptChangeMailOk = 0;
static void *sgptChangeMailAccount = 0;
static void *sgptConnectStage = 0;
static void *sgptConnectDots = 0;
static int sgnConnectString = 0;
static HANDLE sghConnect = 0;
static DWORD sgdwConnectStart = 0;
static void *sgptChangeMailOld = 0;
static void *sgptChangeMailNew = 0;
static void *sgptChangeMailAgain = 0;
static void *sgptMail = 0;
static void *sgptMailAgain = 0;
static void *sgptMailOk = 0;
static BOOL sgfMailCancelled = 0;
static void *sgptResetAccount = 0;
static void *sgptResetMail = 0;
static void *sgptResetOk = 0;

BOOL __stdcall BNetConnectLoop(DWORD dwPass)
{
	BNetConnectShow();
	if (!sghConnect)
	{
		sghConnect = gptComInt->pfnConnect();
		if (!sghConnect)
		{
			D2WinQuitLoop();
			return TRUE;
		}
		BNetClearCancel();
	}
	if (WaitForSingleObject(sghConnect, 0) == WAIT_OBJECT_0)
		D2WinQuitLoop();
	if (BNetGetCancel())
	{
		gptComInt->pfnDisconnect();
		D2WinQuitLoop();
	}
	return TRUE;
}

void __fastcall BNetClear(void)
{
	sgptConnectStage = NULL;
	sgptConnectDots = NULL;
}

void __fastcall BNetConnectBox(void)
{
	D2WINCONTROL *ptChild;

	sgdwConnectStart = GetTickCount();
	MainMenusDestroyBoxChildren();
	MainMenusSetWaitMark(TRUE);
	ptChild = MainMenusCreateBoxChild(226);
	D2WinSetInputChild(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(227);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(228);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5171), 0, 0, 0);
	sgptConnectStage = MainMenusCreateBoxChild(229);
	D2WinChildSetOnTop(sgptConnectStage, TRUE);
	sgptConnectDots = MainMenusCreateBoxChild(230);
	D2WinChildSetOnTop(sgptConnectDots, TRUE);
	sgnConnectString = -1;
	sghConnect = NULL;
	MainMenusSetPending(BNetSetCancel);
	BNetConnectShow();
}

void __fastcall BNetConnectShow(void)
{
	int nStage;
	int nDots;
	char szDots[256];

	if (!sgptConnectStage)
		return;
	gptComInt->pfnGetStage(&nStage);
	switch (nStage)
	{
	case 0:
		sgnConnectString = 5171;
		break;
	case 1:
		sgnConnectString = 5172;
		break;
	case 2:
		sgnConnectString = 5173;
		break;
	case 3:
		sgnConnectString = 5174;
		break;
	case 4:
		sgnConnectString = 5175;
		break;
	case 5:
		sgnConnectString = 5176;
		break;
	case 6:
		sgnConnectString = 5177;
		break;
	default:
		sgnConnectString = -1;
		break;
	}
	D2WinClearTextBox(sgptConnectStage);
	if (sgnConnectString >= 0)
		D2WinTextBoxAddColorLineUnicode(sgptConnectStage, StrGetStringByIndex(sgnConnectString), 0, 0, 0);
	nDots = (int)((GetTickCount() - sgdwConnectStart) / 250 % 20 + 1);
	sprintf(szDots, "%.*s", nDots, "....................");
	D2WinClearTextBox(sgptConnectDots);
	D2WinTextBoxAddLineUTF(sgptConnectDots, szDots);
}

static BOOL __fastcall BNetIsMail(const char *pszMail)
{
	BOOL fMail;
	const char *pszAt;
	const char *pszDot;

	fMail = FALSE;
	pszAt = SStrChr(pszMail, '@');
	if (pszAt)
	{
		pszDot = SStrChr(pszAt, '.');
		if (pszDot && pszAt > pszMail && pszDot > pszAt + 1 && (int)SStrLen(pszMail) > pszDot - pszMail + 1)
			fMail = TRUE;
	}
	return fMail;
}

BOOL __stdcall BNetOnMailOk(_PARAMS *ptMsg)
{
	const Unicode *pwszMail;
	const Unicode *pwszAgain;

	pwszMail = D2WinEditBoxGetString(sgptMail);
	pwszAgain = D2WinEditBoxGetString(sgptMailAgain);
	if (Unicode::strcmp(pwszMail, pwszAgain) == 0)
	{
		char szMail[256];

		Unicode::toUtf(szMail, pwszMail, 256);
		if (!BNetIsMail(szMail))
			MainMenusAskBox(StrGetStringByIndex(11100), StrGetStringByIndex(11101), 5102, 0, MainMenusOnAskClose, NULL, TRUE, FALSE);
		else
		{
			gptComInt->pfnSendEmail(szMail);
			D2WinQuitLoop();
		}
	}
	else
	{
		Unicode awszText[256];

		MainMenusAskBox(NULL, StrGetStringByIndex(11099), 5102, 0, MainMenusOnAskClose, NULL, TRUE, FALSE);
	}
	return TRUE;
}

static BOOL __stdcall BNetOnMailSkipYes(_PARAMS *ptMsg)
{
	gptComInt->pfnSendEmail("");
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall BNetOnMailSkip(_PARAMS *ptMsg)
{
	MainMenusAskBox(NULL, StrGetStringByIndex(11102), 11105, 5103, BNetOnMailSkipYes, MainMenusOnAskClose, FALSE, TRUE);
	return TRUE;
}

BOOL __stdcall BNetOnMailCancel(_PARAMS *ptMsg)
{
	sgfMailCancelled = TRUE;
	D2WinQuitLoop();
	return TRUE;
}

static void __fastcall BNetMailCheck(void)
{
	const Unicode *pwszMail;
	const Unicode *pwszAgain;
	BOOL fText;

	pwszMail = D2WinEditBoxGetString(sgptMail);
	pwszAgain = D2WinEditBoxGetString(sgptMailAgain);
	fText = Unicode::strlen(pwszMail) > 0;
	fText |= Unicode::strlen(pwszAgain) > 0;
	D2WinChildSetEnabled(sgptMailOk, fText);
}

static BOOL __stdcall BNetOnMailChange(_PARAMS *ptMsg)
{
	BNetMailCheck();
	return TRUE;
}

void __fastcall BNetOpenMail(void)
{
	void *ptChild;

	sgfMailCancelled = FALSE;
	MainMenusBackground();
	ptChild = MainMenusCreateChild(290);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11093), 0, 0, 0);
	ptChild = MainMenusCreateChild(291);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11094), 0, 0, 0);
	MainMenusCreateChild(288);
	ptChild = MainMenusCreateChild(292);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11095));
	sgptMail = MainMenusCreateChild(294);
	D2WinEditBoxSetKeyPostProc(sgptMail, BNetOnMailChange);
	MainMenusCreateChild(289);
	ptChild = MainMenusCreateChild(293);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11096));
	sgptMailAgain = MainMenusCreateChild(295);
	D2WinEditBoxSetKeyPostProc(sgptMailAgain, BNetOnMailChange);
	sgptMailOk = MainMenusCreateChild(296);
	MainMenusCreateChild(297);
	MainMenusCreateChild(298);
	D2WinSetKeyFocus(sgptMail);
	D2WinEditBoxSetTabNext(sgptMail, sgptMailAgain);
	D2WinEditBoxSetTabNext(sgptMailAgain, sgptMail);
	BNetMailCheck();
}

BOOL __stdcall BNetMailLoop(DWORD dwPass)
{
	return TRUE;
}

BOOL __fastcall BNetMailCancelled(void)
{
	return sgfMailCancelled;
}

static void __fastcall BNetResetPasswordCheck(void)
{
	const Unicode *pwsz;
	BOOL fOk;

	pwsz = D2WinEditBoxGetString(sgptResetAccount);
	fOk = Unicode::strlen(pwsz) > 2;
	if (fOk)
	{
		char szMail[256];

		pwsz = D2WinEditBoxGetString(sgptResetMail);
		Unicode::toUtf(szMail, pwsz, 256);
		fOk = BNetIsMail(szMail);
	}
	D2WinChildSetEnabled(sgptResetOk, fOk);
}

static BOOL __stdcall BNetOnResetPasswordChange(_PARAMS *ptMsg)
{
	BNetResetPasswordCheck();
	return TRUE;
}

void __fastcall BNetOpenResetPassword(void)
{
	void *ptChild;

	if (!gptComInt->pfnIsConnected())
	{
		MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
		return;
	}
	MainMenusBackground();
	ptChild = MainMenusCreateChild(299);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11114), 0, 0, 0);
	ptChild = MainMenusCreateChild(302);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11103), 0, 0, 0);
	MainMenusCreateChild(303);
	ptChild = MainMenusCreateChild(304);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5224));
	sgptResetAccount = MainMenusCreateChild(305);
	D2WinEditBoxSetMaxLength(sgptResetAccount, 16);
	D2WinEditBoxSetKeyProc(sgptResetAccount, MainMenusAccountFilter);
	D2WinEditBoxSetKeyPostProc(sgptResetAccount, BNetOnResetPasswordChange);
	MainMenusCreateChild(306);
	ptChild = MainMenusCreateChild(307);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11095));
	sgptResetMail = MainMenusCreateChild(308);
	D2WinEditBoxSetKeyPostProc(sgptResetMail, BNetOnResetPasswordChange);
	D2WinEditBoxSetStringUTF(sgptResetAccount, BNET_ACCOUNT(gptParams));
	D2WinSetKeyFocus(sgptResetAccount);
	D2WinEditBoxSetTabNext(sgptResetAccount, sgptResetMail);
	D2WinEditBoxSetTabNext(sgptResetMail, sgptResetAccount);
	sgptResetOk = MainMenusCreateChild(300);
	MainMenusCreateChild(301);
	BNetResetPasswordCheck();
}

static BOOL __stdcall BNetOnResetPasswordDone(_PARAMS *ptMsg)
{
	MainMenusOpenLogin();
	return TRUE;
}

BOOL __stdcall BNetOnResetPasswordOk(_PARAMS *ptMsg)
{
	char szAccount[256];
	char szMail[256];
	const Unicode *pwszAccount;
	const Unicode *pwszMail;

	if (!ptMsg)
	{
		BNetOpenAccountSettings();
		return TRUE;
	}
	if (!D2WinChildGetEnabled(sgptResetOk))
		return TRUE;
	pwszAccount = D2WinEditBoxGetString(sgptResetAccount);
	pwszMail = D2WinEditBoxGetString(sgptResetMail);
	Unicode::toUtf(szAccount, pwszAccount, 256);
	Unicode::toUtf(szMail, pwszMail, 256);
	if (gptComInt->pfnIsConnected() && gptComInt->pfnResetPassword(szAccount, szMail))
	{
		MainMenusAskBox(NULL, StrGetStringByIndex(11104), 5102, 0, BNetOnResetPasswordDone, NULL, TRUE, FALSE);
		return TRUE;
	}
	MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
	return FALSE;
}

BOOL __stdcall BNetOnAccountSettings(_PARAMS *ptMsg)
{
	BNetOpenAccountSettings();
	return TRUE;
}

void __fastcall BNetOpenAccountSettings(void)
{
	void *ptChild;

	if (!gptComInt->pfnIsConnected())
	{
		MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
		return;
	}
	MainMenusBackground();
	ptChild = MainMenusCreateChild(309);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11109), 0, 0, 0);
	ptChild = MainMenusCreateChild(310);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11110), 0, 0, 0);
	ptChild = MainMenusCreateChild(311);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11111), 0, 0, 0);
	ptChild = MainMenusCreateChild(312);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11112), 0, 0, 0);
	MainMenusCreateChild(313);
	MainMenusCreateChild(314);
	MainMenusCreateChild(315);
	MainMenusCreateChild(316);
}

BOOL __stdcall BNetOnChangePassword(_PARAMS *ptMsg)
{
	MainMenusOpenChangePassword();
	return TRUE;
}

BOOL __stdcall BNetOnResetPassword(_PARAMS *ptMsg)
{
	BNetOpenResetPassword();
	return TRUE;
}

BOOL __stdcall BNetOnChangeMail(_PARAMS *ptMsg)
{
	BNetOpenChangeMail();
	return TRUE;
}

BOOL __stdcall BNetOnLogin(_PARAMS *ptMsg)
{
	MainMenusOpenLogin();
	return TRUE;
}

static void __fastcall BNetChangeMailCheck(void)
{
	char szMail[256];
	const Unicode *pwszMail;
	BOOL fOk;

	fOk = Unicode::strlen(D2WinEditBoxGetString(sgptChangeMailAccount)) > 2;
	if (fOk)
	{
		pwszMail = D2WinEditBoxGetString(sgptChangeMailOld);
		Unicode::toUtf(szMail, pwszMail, 256);
		fOk = BNetIsMail(szMail);
		if (fOk)
		{
			pwszMail = D2WinEditBoxGetString(sgptChangeMailNew);
			Unicode::toUtf(szMail, pwszMail, 256);
			fOk = BNetIsMail(szMail);
			if (fOk)
			{
				pwszMail = D2WinEditBoxGetString(sgptChangeMailAgain);
				Unicode::toUtf(szMail, pwszMail, 256);
				fOk = BNetIsMail(szMail);
			}
		}
	}
	D2WinChildSetEnabled(sgptChangeMailOk, fOk);
}

static BOOL __stdcall BNetOnChangeMailChange(_PARAMS *ptMsg)
{
	BNetChangeMailCheck();
	return TRUE;
}

void __fastcall BNetOpenChangeMail(void)
{
	void *ptChild;

	if (!gptComInt->pfnIsConnected())
	{
		MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
		return;
	}
	MainMenusBackground();
	ptChild = MainMenusCreateChild(317);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11116), 0, 0, 0);
	ptChild = MainMenusCreateChild(318);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11120), 0, 0, 0);
	MainMenusCreateChild(319);
	ptChild = MainMenusCreateChild(320);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5224));
	sgptChangeMailAccount = MainMenusCreateChild(321);
	D2WinEditBoxSetStringUTF(sgptChangeMailAccount, BNET_ACCOUNT(gptParams));
	D2WinEditBoxSetMaxLength(sgptChangeMailAccount, 16);
	D2WinEditBoxSetKeyProc(sgptChangeMailAccount, MainMenusAccountFilter);
	D2WinEditBoxSetKeyPostProc(sgptChangeMailAccount, BNetOnChangeMailChange);
	MainMenusCreateChild(322);
	ptChild = MainMenusCreateChild(323);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11117));
	sgptChangeMailOld = MainMenusCreateChild(324);
	D2WinEditBoxSetKeyPostProc(sgptChangeMailOld, BNetOnChangeMailChange);
	MainMenusCreateChild(325);
	ptChild = MainMenusCreateChild(326);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11118));
	sgptChangeMailNew = MainMenusCreateChild(327);
	D2WinEditBoxSetKeyPostProc(sgptChangeMailNew, BNetOnChangeMailChange);
	MainMenusCreateChild(328);
	ptChild = MainMenusCreateChild(329);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11119));
	sgptChangeMailAgain = MainMenusCreateChild(330);
	D2WinEditBoxSetKeyPostProc(sgptChangeMailAgain, BNetOnChangeMailChange);
	sgptChangeMailOk = MainMenusCreateChild(331);
	MainMenusCreateChild(332);
	D2WinSetKeyFocus(sgptChangeMailAccount);
	D2WinEditBoxSetTabNext(sgptChangeMailAccount, sgptChangeMailOld);
	D2WinEditBoxSetTabNext(sgptChangeMailOld, sgptChangeMailNew);
	D2WinEditBoxSetTabNext(sgptChangeMailNew, sgptChangeMailAgain);
	D2WinEditBoxSetTabNext(sgptChangeMailAgain, sgptChangeMailAccount);
	BNetChangeMailCheck();
}

BOOL __stdcall BNetOnChangeMailOk(_PARAMS *ptMsg)
{
	if (!ptMsg)
	{
		BNetOpenAccountSettings();
		return TRUE;
	}
	if (D2WinChildGetEnabled(sgptChangeMailOk))
	{
		const Unicode *pwszAccount;
		const Unicode *pwszOld;
		const Unicode *pwszNew;
		const Unicode *pwszAgain;

		pwszAccount = D2WinEditBoxGetString(sgptChangeMailAccount);
		pwszOld = D2WinEditBoxGetString(sgptChangeMailOld);
		pwszNew = D2WinEditBoxGetString(sgptChangeMailNew);
		pwszAgain = D2WinEditBoxGetString(sgptChangeMailAgain);
		if (Unicode::strcmp(pwszNew, pwszAgain) == 0)
		{
			if (Unicode::strcmp(pwszOld, pwszNew) != 0)
			{
				char szAccount[256];
				char szOld[256];
				char szNew[256];
				char szAgain[256];

				Unicode::toUtf(szAccount, pwszAccount, 256);
				Unicode::toUtf(szOld, pwszOld, 256);
				Unicode::toUtf(szNew, pwszNew, 256);
				Unicode::toUtf(szAgain, pwszNew, 256);
				if (gptComInt->pfnIsConnected() && gptComInt->pfnChangeEmail(szAccount, szOld, szNew))
				{
					MainMenusOpenLogin();
					return TRUE;
				}
				MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
				return FALSE;
			}
			else
			{
				Unicode awszText[256];

				MainMenusAskBox(NULL, StrGetStringByIndex(11121), 5102, 0, MainMenusOnAskClose, NULL, TRUE, FALSE);
			}
		}
		else
		{
			Unicode awszText[256];

			MainMenusAskBox(NULL, StrGetStringByIndex(11122), 5102, 0, MainMenusOnAskClose, NULL, TRUE, FALSE);
		}
	}
	return TRUE;
}
