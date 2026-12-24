/* The statement logic of the four functions that count the skills, UISpellselDrawList, UISpellselAddToList, UISpellselDraw with its parts, UISpellselDrawScrollHint, UISpellselTestKey, UISpellselDrawCharges, UISpellselBindFreeKeys, UISpellselBindKey and UISpellselGetClassIconCel follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\spellsel.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"
#include "D2Lang.h"

#define SPELLSEL_KEYS		16
#define SPELLSEL_SLOTS		60

#pragma pack(push, 1)
struct SPELLSELICONS
{
 	HCELFILE	hCel;
 	char		szName[30];
};

struct SPELLSELLIST
{
 	int			anX[SPELLSEL_SLOTS];
 	int			anY[SPELLSEL_SLOTS];
 	int			anSkill[SPELLSEL_SLOTS];
 	int			anOwner[SPELLSEL_SLOTS];
 	BYTE		bCount;
 	DWORD		dwMode;
};

#pragma pack(pop)

static SPELLSELICONS sgatSpellSelIcons[7] =
{
	{ NULL, "Spells\\AmSkillicon" },
	{ NULL, "Spells\\SoSkillicon" },
	{ NULL, "Spells\\NeSkillicon" },
	{ NULL, "Spells\\PaSkillicon" },
	{ NULL, "Spells\\BaSkillicon" },
	{ NULL, "Spells\\DrSkillicon" },
	{ NULL, "Spells\\AsSkillicon" },
};
static int sganSpellKeyHand[SPELLSEL_KEYS];
static SPELLSELLIST sgtSpellList;
static int sganRowY[6];
static int sganSpellSelCount[SPELLSEL_KEYS];
static DWORD sgadwSpellSelStates[4];
static int sgnLastKey;
static int sganKeySkill[SPELLSEL_KEYS];
static DWORD sgadwSpellSelUnusedF[SPELLSEL_KEYS];   /* STAND-IN: dead data (64 unread bytes behind the key skills in 1.07 .bss) */
static int sganSpellSelKeyOwner[SPELLSEL_KEYS];
HCELFILE sghSpellSelIcons = 0;
static DWORD sgfSpellSelLeft = 0;
void UISpellselDrawLeftHand(void);
void UISpellselDrawRightHand(BOOL fNoDraw);
void UISpellselDrawLeftHints(void);
void UISpellselDrawRightHints(void);
static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY);
static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY);
static BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight);

/* STAND-IN: dead function: 1.14d has it without a caller (004a8a20), first of this file; line 573 behind it is 1.10's */
DWORD __fastcall UISpellselGetSeven(void)
{
	return 7;
}

void __fastcall UISpellselInit(void)
{
	int i;

	sghSpellSelIcons = UILoadCel("Spells\\Skillicon");
	sgatSpellSelIcons[gbPlayerType].hCel = UILoadCel(sgatSpellSelIcons[gbPlayerType].szName);
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellSelCount[i] = -1;
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellSelKeyOwner[i] = -1;
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellKeyHand[i] = -1;
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganKeySkill[i] = -1;
	memset(&sgtSpellList, 0, sizeof(sgtSpellList));
	for (i = 0; i < SPELLSEL_SLOTS; i++)
		sgtSpellList.anOwner[i] = -1;
	sgadwSpellSelStates[0] = 0;
	sgadwSpellSelStates[1] = 0;
	sgadwSpellSelStates[2] = 0;
	sgadwSpellSelStates[3] = 0;
}

void __fastcall UISpellselShutdown(void)
{
	int i;

	if (sghSpellSelIcons)
	{
		ArchiveFreeCel(sghSpellSelIcons);
		sghSpellSelIcons = NULL;
	}
	if (sgatSpellSelIcons[gbPlayerType].hCel)
	{
		ArchiveFreeCel(sgatSpellSelIcons[gbPlayerType].hCel);
		sgatSpellSelIcons[gbPlayerType].hCel = NULL;
	}
	for (i = 0; i < 7; i++)
	{
		if (sgatSpellSelIcons[i].hCel)
		{
			ArchiveFreeCel(sgatSpellSelIcons[i].hCel);
			sgatSpellSelIcons[i].hCel = NULL;
		}
	}
}

static __inline HCELFILE UISpellselGetSkillIconCel(const SKILLSTXT *ptSkillTxt)
{
	int nClass;

	nClass = SkillsGetTypeCharClass(ptSkillTxt->skill);
	if (nClass >= 0 && nClass < 7)
	{
		if (!sgatSpellSelIcons[nClass].hCel)
			sgatSpellSelIcons[nClass].hCel = UILoadCel(sgatSpellSelIcons[nClass].szName);
		return sgatSpellSelIcons[nClass].hCel;
	}
	return sghSpellSelIcons;
}

HCELFILE __fastcall UISpellselGetClassIconCel(const SKILLSTXT *ptSkillTxt)
{
	int nSkill;
	int nClass;

	if (!ptSkillTxt)
		return sgatSpellSelIcons[gbPlayerType].hCel;
	nSkill = ptSkillTxt->skill;
	nClass = SkillsGetTypeCharClass(nSkill);
	if (nClass >= 0 && nClass < 7)
	{
		if (!sgatSpellSelIcons[nClass].hCel)
			sgatSpellSelIcons[nClass].hCel = UILoadCel(sgatSpellSelIcons[nClass].szName);
		return sgatSpellSelIcons[nClass].hCel;
	}
	return sghSpellSelIcons;
}

void __fastcall UISpellselSetLeftShown(DWORD dwValue)
{
	sgfSpellSelLeft = dwValue;
}

DWORD __fastcall UISpellselCalcIconMode(UNIT *ptUnit, SKILL *hSkill)
{
	DWORD dwState;

	dwState = PlrSkillsTestUsable(ptUnit, hSkill);
	if (dwState)
		return (dwState == 6) ? 4 : 1;
	return 0;
}

void __fastcall UISpellselDrawScrollHint(const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nCount, int nX, int nY)
{
	char szCount[12];
	const Unicode *pwszBreak;
	WORD wName, wText;

	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		if (dwMode != 1)
			dwMode = 0;
	}
	else
		dwMode = 1;
	if (!UISpellselTestPointerInBox(nX, nY, 48, 48))
		return;
	pwszBreak = StrGetStringByIndex(3998);
	Unicode wszText[256];
	wText = UISkillDescGetNameStringIndex(ptSkillTxt->skill, 0);
	wName = UISkillDescGetNameStringIndex(ptSkillTxt->skill, 1);
	Unicode::strcpy(wszText, StrGetStringByIndex(wName));
	Unicode::strcat(wszText, pwszBreak);
	Unicode::strcat(wszText, StrGetStringByIndex(4188));
	Unicode::strcat(wszText, StrGetStringByIndex(3997));
	Unicode wszCount[10];
	wsprintfA(szCount, "%i", nCount);
	Unicode::toUnicode(wszCount, szCount, 9);
	Unicode::strcat(wszText, wszCount);
	Unicode::strcat(wszText, pwszBreak);
	Unicode::strcat(wszText, StrGetStringByIndex(wText));
	D2WinFontSetHoverText(wszText, nX, nY - 50, dwMode, 1);
}

void __fastcall UISpellselDrawSkillHint(SKILLSTXT *ptSkill, DWORD dwIconMode, DWORD dwLevel, int nCharges, int nX, int nY)
{
	DWORD dwColor;

	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		dwColor = (dwIconMode == 1);
	}
	else
	{
		dwColor = 1;
	}
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		UISkillDescDrawButtonHint(UnitGetPlayer(), ptSkill->skill, dwLevel, nCharges, dwColor, nX, nY);
	}
}

void __fastcall UISpellselWriteKeyLabel(DWORD dwCommand, int nX, int nY, DWORD dwColor)
{
	const Unicode *pwszKey;
	Unicode *pwszEnd;
	int nWidth;

	if (UICmdTblFindKey(dwCommand, 1) == 65535)
		return;
	static Unicode wszShort[16];
	pwszKey = UICmdTblFormatKeyShortName(dwCommand, 1);
	nWidth = D2WinFontGetTextWidth(pwszKey);
	if (nWidth > 40)
	{
		Unicode::strncpy(wszShort, pwszKey, 16);
		pwszKey = wszShort;
		pwszEnd = &wszShort[Unicode::strlen(wszShort)];
		do
		{
			pwszEnd--;
			pwszEnd->wUnit = 0;
			nWidth = D2WinFontGetTextWidth(wszShort);
		} while (nWidth > 40);
	}
	if (nWidth > 13)
		nX += 13 - nWidth;
	D2WinFontDrawText(pwszKey, nX, nY, dwColor, 0);
}

static void __fastcall UISpellselDrawCharges(int nCharges, int nX, int nY)
{
	char szCharges[16];
	Unicode wszCharges[16];
	int nLength;
	int nWidth;
	int nTextX;
	int nTextY;

	if (nCharges <= 0)
		return;
	Unicode::toUnicode(wszCharges, itoa(nCharges, szCharges, 10), 16);
	nLength = Unicode::strlen(wszCharges);
	if (D2WinFontGetTextWidth(wszCharges) > 40)
	{
		do
			wszCharges[nLength--].wUnit = 0;
		while (D2WinFontGetTextWidth(wszCharges) > 40);
	}
	nTextX = nX + 4;
	nTextY = nY - 1;
	nWidth = D2WinFontGetTextWidth(wszCharges);
	D2WinFontDrawText(wszCharges, nTextX, nTextY, 3, 0);
}

void __fastcall UISpellselDrawSkillIcon(HCELFILE hCelFile, SKILLSTXT *ptSkill, int nOwner, int nCharges, DWORD dwIconMode, int nX, int nY, DWORD dwLeftSkill)
{
	D2CELCONTEXT tCelContext;
	const SKILLDESCTXT *ptDesc;
	DWORD dwFrame;
	DWORD dwMode;
	UNIT *ptPlayer;
	INVENTORY *hInventory;
	UNIT *ptItem;
	UNIT *ptOther;
	UNIT *ptSecond;
	int i;

	ptDesc = SkillGetDescRow(ptSkill->skill);
	if (ptDesc == NULL)
		return;
	dwFrame = ptDesc->iconcel;
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		if (dwIconMode == 0)
			dwMode = 0;
		else if (dwIconMode == 1)
			dwMode = 1;
		else
			dwMode = (dwIconMode == 4) ? 4 : 1;
	}
	else
		dwMode = dwIconMode;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, dwMode);
	if (dwLeftSkill)
		UISpellselDrawLeftKeyNames(ptSkill, nOwner, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkill, nOwner, nX, nY);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (hInventory = ptPlayer->ptInventory) != 0)
	{
		switch (ptSkill->skill)
		{
		case 2:
			ptItem = INVENTORYFindEquippedMatch(hInventory);
			if (ptItem && ITEMSGetTypeThrowable(ptItem) && ITEMSGetTypeStackable(ptItem))
				nCharges = StatsUnitGetValue(ptItem, 70, 0);
			break;
		case 4:
			ptItem = INVENTORYFindEquippedMatch(hInventory);
			ptOther = INVENTORYGetLocSlot(hInventory, 4);
			ptSecond = INVENTORYGetLocSlot(hInventory, 5);
			if (ptItem == ptOther)
				ptOther = ptSecond;
			if (ptOther && ITEMSIsA(ptOther, 45) && ITEMSGetTypeThrowable(ptOther) && ITEMSGetTypeStackable(ptOther))
				nCharges = StatsUnitGetValue(ptOther, 70, 0);
			break;
		}
	}
	UISpellselDrawCharges(nCharges, nX, nY);
}

static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY)
{
	if (sganKeySkill[0] == ptSkillTxt->skill && sganSpellSelKeyOwner[0] == nOwner && sganKeySkill[0] != -1 && sganSpellKeyHand[0] == 1)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[1] == ptSkillTxt->skill && sganSpellSelKeyOwner[1] == nOwner && sganKeySkill[1] != -1 && sganSpellKeyHand[1] == 1)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[2] == ptSkillTxt->skill && sganSpellSelKeyOwner[2] == nOwner && sganKeySkill[2] != -1 && sganSpellKeyHand[2] == 1)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[3] == ptSkillTxt->skill && sganSpellSelKeyOwner[3] == nOwner && sganKeySkill[3] != -1 && sganSpellKeyHand[3] == 1)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[4] == ptSkillTxt->skill && sganSpellSelKeyOwner[4] == nOwner && sganKeySkill[4] != -1 && sganSpellKeyHand[4] == 1)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[5] == ptSkillTxt->skill && sganSpellSelKeyOwner[5] == nOwner && sganKeySkill[5] != -1 && sganSpellKeyHand[5] == 1)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[6] == ptSkillTxt->skill && sganSpellSelKeyOwner[6] == nOwner && sganKeySkill[6] != -1 && sganSpellKeyHand[6] == 1)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[7] == ptSkillTxt->skill && sganSpellSelKeyOwner[7] == nOwner && sganKeySkill[7] != -1 && sganSpellKeyHand[7] == 1)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[8] == ptSkillTxt->skill && sganSpellSelKeyOwner[8] == nOwner && sganKeySkill[8] != -1 && sganSpellKeyHand[8] == 1)
	{
		UISpellselWriteKeyLabel(46, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[9] == ptSkillTxt->skill && sganSpellSelKeyOwner[9] == nOwner && sganKeySkill[9] != -1 && sganSpellKeyHand[9] == 1)
	{
		UISpellselWriteKeyLabel(47, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[10] == ptSkillTxt->skill && sganSpellSelKeyOwner[10] == nOwner && sganKeySkill[10] != -1 && sganSpellKeyHand[10] == 1)
	{
		UISpellselWriteKeyLabel(48, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[11] == ptSkillTxt->skill && sganSpellSelKeyOwner[11] == nOwner && sganKeySkill[11] != -1 && sganSpellKeyHand[11] == 1)
	{
		UISpellselWriteKeyLabel(49, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[12] == ptSkillTxt->skill && sganSpellSelKeyOwner[12] == nOwner && sganKeySkill[12] != -1 && sganSpellKeyHand[12] == 1)
	{
		UISpellselWriteKeyLabel(50, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[13] == ptSkillTxt->skill && sganSpellSelKeyOwner[13] == nOwner && sganKeySkill[13] != -1 && sganSpellKeyHand[13] == 1)
	{
		UISpellselWriteKeyLabel(51, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[14] == ptSkillTxt->skill && sganSpellSelKeyOwner[14] == nOwner && sganKeySkill[14] != -1 && sganSpellKeyHand[14] == 1)
	{
		UISpellselWriteKeyLabel(52, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[15] == ptSkillTxt->skill && sganSpellSelKeyOwner[15] == nOwner && sganKeySkill[15] != -1 && sganSpellKeyHand[15] == 1)
	{
		UISpellselWriteKeyLabel(53, nX + 34, nY - 35, 4);
	}
}

static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY)
{
	if (sganKeySkill[0] == ptSkillTxt->skill && sganSpellSelKeyOwner[0] == nOwner && sganKeySkill[0] != -1 && sganSpellKeyHand[0] == 0)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[1] == ptSkillTxt->skill && sganSpellSelKeyOwner[1] == nOwner && sganKeySkill[1] != -1 && sganSpellKeyHand[1] == 0)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[2] == ptSkillTxt->skill && sganSpellSelKeyOwner[2] == nOwner && sganKeySkill[2] != -1 && sganSpellKeyHand[2] == 0)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[3] == ptSkillTxt->skill && sganSpellSelKeyOwner[3] == nOwner && sganKeySkill[3] != -1 && sganSpellKeyHand[3] == 0)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[4] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[4] == nOwner && sganKeySkill[4] != -1 && sganSpellKeyHand[4] == 0)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[5] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[5] == nOwner && sganKeySkill[5] != -1 && sganSpellKeyHand[5] == 0)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[6] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[6] == nOwner && sganKeySkill[6] != -1 && sganSpellKeyHand[6] == 0)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[7] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[7] == nOwner && sganKeySkill[7] != -1 && sganSpellKeyHand[7] == 0)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[8] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[8] == nOwner && sganKeySkill[8] != -1 && sganSpellKeyHand[8] == 0)
	{
		UISpellselWriteKeyLabel(46, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[9] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[9] == nOwner && sganKeySkill[9] != -1 && sganSpellKeyHand[9] == 0)
	{
		UISpellselWriteKeyLabel(47, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[10] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[10] == nOwner && sganKeySkill[10] != -1 && sganSpellKeyHand[10] == 0)
	{
		UISpellselWriteKeyLabel(48, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[11] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[11] == nOwner && sganKeySkill[11] != -1 && sganSpellKeyHand[11] == 0)
	{
		UISpellselWriteKeyLabel(49, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[12] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[12] == nOwner && sganKeySkill[12] != -1 && sganSpellKeyHand[12] == 0)
	{
		UISpellselWriteKeyLabel(50, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[13] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[13] == nOwner && sganKeySkill[13] != -1 && sganSpellKeyHand[13] == 0)
	{
		UISpellselWriteKeyLabel(51, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[14] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[14] == nOwner && sganKeySkill[14] != -1 && sganSpellKeyHand[14] == 0)
	{
		UISpellselWriteKeyLabel(52, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[15] == (int)ptSkillTxt->skill && sganSpellSelKeyOwner[15] == nOwner && sganKeySkill[15] != -1 && sganSpellKeyHand[15] == 0)
	{
		UISpellselWriteKeyLabel(53, nX + 34, nY - 35, 4);
	}
}

void __fastcall UISpellselDrawListSkillIcon(const SKILLSTXT *ptSkillTxt, int nOwner, int nCharges, DWORD dwMode, int nX, int nY, DWORD fLeft)
{
	D2CELCONTEXT tCelContext;
	const SKILLDESCTXT *ptDesc;
	HCELFILE hCelFile;
	DWORD dwFrame;
	DWORD dwDrawMode;
	int i;

	hCelFile = UISpellselGetSkillIconCel(ptSkillTxt);
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return;
	dwFrame = ptDesc->iconcel;
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		if (dwMode == 0)
			dwDrawMode = 0;
		else if (dwMode == 1)
			dwDrawMode = 1;
		else
			dwDrawMode = (dwMode == 4) ? 4 : 1;
	}
	else
		dwDrawMode = dwMode;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, dwDrawMode);
	if (fLeft)
		UISpellselDrawLeftKeyNames(ptSkillTxt, nOwner, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkillTxt, nOwner, nX, nY);
	UISpellselDrawCharges(nCharges, nX, nY);
}

static __inline int UISpellselAddToList(int nX, BOOL fLeft, DWORD dwMode, SKILL *hSkill, int nY)
{
	sgtSpellList.anX[sgtSpellList.bCount] = nX;
	sgtSpellList.anY[sgtSpellList.bCount] = nY;
#line 573
	sgtSpellList.anSkill[sgtSpellList.bCount] = (int)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	SkillsGetNodeItemData(hSkill, &sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
	sgtSpellList.dwMode = dwMode;
	sgtSpellList.bCount++;
	if (!fLeft)
		nX -= 48;
	else
		nX += 48;
	return nX;
}

static void __fastcall UISpellselDrawList(UNIT *ptUnit, int nStartX, BOOL fLeft, BOOL fHints, BOOL fNoDraw)
{
	BYTE abPoolShown[256];
	SKILL *hNext;
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	DWORD dwMode;
	int nX, nY;
	int nStep;
	int nRow, nShownRow;
	int nOwner, nCharges, nCount;
	BOOL fItem;

	nY = gnScreenHeight - 86;
	nShownRow = 0;
	nStep = fLeft ? 48 : -48;
	memset(abPoolShown, 0, sizeof(abPoolShown));
	for (nRow = 0; nRow < 5; nRow++)
	{
		nX = nStartX;
		for (hSkill = (SKILL *)UnitGetFirstSkill(ptUnit); hSkill; hSkill = hNext)
		{
			hNext = SkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt == NULL)
				continue;
			ptDesc = SkillGetDescRow(ptSkillTxt->skill);
			if (ptDesc == NULL)
				continue;
			if (fLeft && !(ptSkillTxt->abFlags[SKILLSTXT_FLAG_leftskill >> 3] & gdwBitMasks[SKILLSTXT_FLAG_leftskill & 7]))
				continue;
			if (ptSkillTxt->abFlags[SKILLSTXT_FLAG_passive >> 3] & gdwBitMasks[SKILLSTXT_FLAG_passive & 7])
				continue;
			if (SkillsGetNodeFlags(hSkill) & 8)
				continue;
			nOwner = -1;
			nCharges = 0;
			nCount = 0;
			fItem = SkillsGetNodeItemData(hSkill, &nOwner, 0, 0, &nCharges);
			if (!fLeft && !fItem)
			{
				nCount = SkillsGetNodeCount(hSkill);
				if (nCount > 0 && (ptSkillTxt->abFlags[SKILLSTXT_FLAG_scroll >> 3] & gdwBitMasks[SKILLSTXT_FLAG_scroll & 7]))
					fItem = TRUE;
			}
			if (nRow < 4)
			{
				if (fItem)
					continue;
				if (nRow != ptDesc->ListRow)
					continue;
			}
			else if (!fItem)
				continue;
			dwMode = UISpellselCalcIconMode(ptUnit, hSkill);
			if (nShownRow < nRow)
			{
				nY -= 48;
				nShownRow = nRow;
			}
			if (ptDesc->ListPool > 0 && ptDesc->ListPool < 256)
			{
				if (abPoolShown[ptDesc->ListPool] > 0)
					continue;
				abPoolShown[ptDesc->ListPool] = 1;
			}
			if (!fHints)
			{
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, nOwner, nCharges, dwMode, nX, nY, fLeft);
				nX = UISpellselAddToList(nX, fLeft, dwMode, hSkill, nY);
			}
			else
			{
				if (!nCount)
					UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptUnit, hSkill, 1), nCharges, nX, nY);
				else
					UISpellselDrawScrollHint(ptSkillTxt, dwMode, nCount, nX, nY);
				nX += nStep;
			}
			switch (nRow)
			{
			case 1:
				sganRowY[0] = nY;
				break;
			case 2:
				sganRowY[1] = nY;
				break;
			case 3:
				sganRowY[2] = nY;
				break;
			case 4:
				sganRowY[3] = nY;
				break;
			}
		}
	}
}

void __fastcall UISpellselDraw(void)
{
	int i;

	memset(&sgtSpellList, 0, sizeof(sgtSpellList));
	for (i = 0; i < SPELLSEL_SLOTS; i++)
		sgtSpellList.anOwner[i] = -1;
	UISpellselDrawLeftHand();
	UISpellselDrawRightHand(FALSE);
	UISpellselDrawLeftHints();
	UISpellselDrawRightHints();
}

void UISpellselDrawLeftHand(void)
{
	if (!sgfSpellSelLeft)
		return;
	sgtSpellList.bCount = 0;
	UISpellselDrawList(UnitGetPlayer(), 80, TRUE, FALSE, FALSE);
}

void UISpellselDrawRightHand(BOOL fNoDraw)
{
	if (sgfSpellSelLeft)
		return;
	sgtSpellList.bCount = 0;
	UISpellselDrawList(UnitGetPlayer(), gnScreenWidth - 128, FALSE, FALSE, fNoDraw);
}

void UISpellselDrawLeftHints(void)
{
	if (!sgfSpellSelLeft)
		return;
	UISpellselDrawList(UnitGetPlayer(), 80, TRUE, TRUE, FALSE);
}

void UISpellselDrawRightHints(void)
{
	if (sgfSpellSelLeft)
		return;
	UISpellselDrawList(UnitGetPlayer(), gnScreenWidth - 128, FALSE, TRUE, FALSE);
}

static BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = CursorGetX();
	nCursorY = CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

int __fastcall UISpellselGetNumScrollIdentify(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;

	if (ptUnit == NULL)
		return 0;
	for (hSkill = (SKILL *)UnitGetFirstSkill(ptUnit); hSkill != 0; hSkill = SkillsNodeGetNext(hSkill))
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt != NULL && (int)SkillsGetNodeCount(hSkill) > 0 && ptSkillTxt->skill == nSkill)
			return 0;
	}
	return 0;
}

int __fastcall UISpellselGetNumScrollTownportal(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;

	if (ptUnit == NULL)
		return 0;
	for (hSkill = (SKILL *)UnitGetFirstSkill(ptUnit); hSkill != 0; hSkill = SkillsNodeGetNext(hSkill))
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt != NULL && (int)SkillsGetNodeCount(hSkill) > 0 && ptSkillTxt->skill == nSkill)
			return 0;
	}
	return 0;
}

int __fastcall UISpellselGetNumBookIdentify(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;

	if (ptUnit == NULL)
		return 0;
	for (hSkill = (SKILL *)UnitGetFirstSkill(ptUnit); hSkill != 0; hSkill = SkillsNodeGetNext(hSkill))
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt != NULL && (int)SkillsGetNodeCount(hSkill) > 0 && ptSkillTxt->skill == nSkill)
			return 0;
	}
	return 0;
}

int __fastcall UISpellselGetNumBookTownportal(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;

	if (ptUnit == NULL)
		return 0;
	for (hSkill = (SKILL *)UnitGetFirstSkill(ptUnit); hSkill != 0; hSkill = SkillsNodeGetNext(hSkill))
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt != NULL && (int)SkillsGetNodeCount(hSkill) > 0 && ptSkillTxt->skill == nSkill)
			return 0;
	}
	return 0;
}

void __stdcall UISpellselOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *hUnit;
	SKILL *hSkill;
	int nY;
	BOOL fChosen;
	int nCharges;
	int i;

	hUnit = UnitGetPlayer();
#line 954
	D2ASSERT(hUnit);
	nY = CursorGetY();
	fChosen = FALSE;
	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (!UISpellselTestPointerInBox(sgtSpellList.anX[i], sgtSpellList.anY[i], 48, 48))
			continue;
		hSkill = SkillsFindByKey(UnitGetPlayer(), (DWORD)sgtSpellList.anSkill[i], (DWORD)sgtSpellList.anOwner[i]);
		if (SkillsGetNodeItemId(hSkill) != -1 && SkillsGetNodeItemData(hSkill, 0, 0, 0, &nCharges) && nCharges <= 0)
		{
			if (UIGetState(3))
				UIChangeState(3, 1, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		MsgSendCommandTwoDwords(60, sgtSpellList.anSkill[i] + (sgfSpellSelLeft ? 0x80000000 : 0), sgtSpellList.anOwner[i]);
		UIChangeState(3, 1, 0);
		sgfSpellSelLeft = 0;
		fChosen = TRUE;
		GameButtonsRelease();
	}
	if (nY <= gnScreenHeight - 49 && !fChosen && UIGetState(3))
		UIChangeState(3, 1, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static __inline BOOL UISpellselTestKey(int nKey)
{
	UNIT *ptPlayer;
	SKILL *hSkill;
	int nCharges;

	if (sganKeySkill[nKey] == -1)
		return FALSE;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return FALSE;
	hSkill = SkillsFindByKey(ptPlayer, (DWORD)sganKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
	if (!hSkill)
		return FALSE;
	if (SkillsGetNodeItemId(hSkill) != -1 && SkillsGetNodeItemData(hSkill, 0, 0, 0, &nCharges) && nCharges <= 0)
		return FALSE;
	return TRUE;
}

void __fastcall UISpellselCycleKey(int nStep)
{
	int nDirection;
	int nKey;
	int nFound;
	int i;

	if (UnitTestNoControlUnitOrDead())
		return;
	nDirection = (nStep > 0) ? 1 : -1;
	if (nStep < 0)
		nStep = -nStep;
	if (nStep == 0)
		return;
	nFound = -1;
	nKey = sgnLastKey + nDirection;
	for (i = 0; i < SPELLSEL_KEYS; i++)
	{
		if (nKey < 0)
			nKey = SPELLSEL_KEYS - 1;
		else if (nKey >= SPELLSEL_KEYS)
			nKey = 0;
		if (sganKeySkill[nKey] != -1 && sganSpellKeyHand[nKey] == 0 && UISpellselTestKey(nKey))
		{
			nFound = nKey;
			if (--nStep == 0)
				break;
		}
		nKey += nDirection;
	}
	if (nFound != -1)
		UISpellselUseKey(nFound);
}

static __inline void UISpellselUnbindSkillKeys(const SKILLSTXT *ptSkillTxt, int nCount)
{
	int nKey;
	int *pnSlot;

	for (int i = 0; i < SPELLSEL_SLOTS; i++)
	{
		pnSlot = &sgtSpellList.anSkill[i];
		if (*pnSlot != ptSkillTxt->skill)
		{
			continue;
		}
		for (int j = 0; j < SPELLSEL_KEYS; j++)
		{
			if (sganKeySkill[j] != *pnSlot)
			{
				continue;
			}
			if (nCount <= 0)
			{
				sganKeySkill[j] = -1;
				sganSpellKeyHand[j] = -1;
				sganSpellSelKeyOwner[j] = -1;
				nKey = (j << 16) + 65535;
				MsgSendCommandTwoDwords(81, nKey, -1);
			}
		}
	}
}

void __fastcall UISpellselUnbindEmptyScrollKeys(void)
{
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;
	UNIT *hPlayer;

	hPlayer = UnitGetPlayer();
	hSkill = (SKILL *)UnitGetFirstSkill(hPlayer);
#line 1143
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt->abFlags[SKILLSTXT_FLAG_scroll >> 3] & gdwBitMasks[SKILLSTXT_FLAG_scroll & 7])
		{
			nCount = SkillsGetNodeCount(hSkill);
			UISpellselUnbindSkillKeys(ptSkillTxt, nCount);
		}
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
}

void __fastcall UISpellselBindKeyAtPointer(int nKey)
{
	int i, j;

	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (!UISpellselTestPointerInBox(sgtSpellList.anX[i], sgtSpellList.anY[i], 48, 48))
			continue;
		if (sganKeySkill[nKey] != -1)
			MsgSendCommandTwoDwords(81, (nKey << 16) + 65535, -1);
		sganKeySkill[nKey] = sgtSpellList.anSkill[i];
		if (!sgfSpellSelLeft)
			sganSpellKeyHand[nKey] = 0;
		else
			sganSpellKeyHand[nKey] = 1;
		sganSpellSelKeyOwner[nKey] = sgtSpellList.anOwner[i];
		MsgSendCommandTwoDwords(81, (nKey << 16) + sganKeySkill[nKey] + (sganSpellKeyHand[nKey] ? 32768 : 0), sganSpellSelKeyOwner[nKey]);
		for (j = 0; j < SPELLSEL_KEYS; j++)
		{
			if (sganKeySkill[nKey] == sganKeySkill[j] && sganSpellSelKeyOwner[nKey] == sganSpellSelKeyOwner[j] && nKey != j)
			{
				sganKeySkill[j] = -1;
				sganSpellKeyHand[j] = -1;
				sganSpellSelKeyOwner[j] = -1;
				MsgSendCommandTwoDwords(81, (j << 16) + 65535, -1);
			}
		}
	}
}

void __fastcall UISpellselUseKey(int nKey)
{
	UNIT *ptPlayer;

	if (!UISpellselTestKey(nKey))
		return;
	ptPlayer = UnitGetPlayer();
	sgnLastKey = nKey;
	MsgSendCommandTwoDwords(60, sganKeySkill[nKey] + (sganSpellKeyHand[nKey] ? 0x80000000 : 0), sganSpellSelKeyOwner[nKey]);
	if (sganSpellKeyHand[nKey])
		SkillsCacheLeftSkill(ptPlayer, (DWORD)sganKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
	else
		SkillsCacheRightSkill(ptPlayer, (DWORD)sganKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
}

void __fastcall UISpellselSetKeyBinding(DWORD dwKey, int nSkill, DWORD dwHand, int nOwner)
{
	sganKeySkill[dwKey] = nSkill;
	sganSpellKeyHand[dwKey] = dwHand;
	sganSpellSelKeyOwner[dwKey] = nOwner;
}

/* STAND-IN: dead function: in the image until 1.06b, without a caller in 1.14d at the same place; 1.10's slots, owner and message from UISpellselBindKeyAtPointer */
static void __fastcall UISpellselBindKey(int nKey, int nSlot)
{
	if (nKey < SPELLSEL_KEYS && sganKeySkill[nKey] == -1)
	{
		sganKeySkill[nKey] = sgtSpellList.anSkill[nSlot];
		if (!sgfSpellSelLeft)
			sganSpellKeyHand[nKey] = 0;
		else
			sganSpellKeyHand[nKey] = 1;
		sganSpellSelKeyOwner[nKey] = sgtSpellList.anOwner[nSlot];
		MsgSendCommandTwoDwords(81, (nKey << 16) + sganKeySkill[nKey] + (sganSpellKeyHand[nKey] ? 32768 : 0), sganSpellSelKeyOwner[nKey]);
	}
}

void __fastcall UISpellselBindFreeKeys(void)
{
	UNIT *ptPlayer;
	SKILL *hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nKey;
	int i;

	ptPlayer = UnitGetPlayer();
	hSkill = (SKILL *)UnitGetFirstSkill(ptPlayer);
#line 1316
	D2ASSERT(hSkill);
	nKey = 0;
	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		hSkill = SkillsFindByKeyAnyItem(ptPlayer, sgtSpellList.anSkill[i]);
		if (!hSkill)
			continue;
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (!ptSkillTxt || ptSkillTxt->abFlags[SKILLSTXT_FLAG_passive >> 3] & gdwBitMasks[SKILLSTXT_FLAG_passive & 7] || nKey >= SPELLSEL_KEYS)
			continue;
		UISpellselBindKey(nKey, i);
		nKey++;
	}
}
