#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\D2Client\\UI\\spellsel.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"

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
static int sganRowY[4];
static DWORD sgadwSpellSelUnused[2];
static int sganSpellSelCount[SPELLSEL_KEYS];
static DWORD sgadwSpellSelStates[4];
static int sgnLastKey;
static int sganKeySkill[SPELLSEL_KEYS];
static DWORD sgadwSpellSelUnusedF[SPELLSEL_KEYS];
static int sganSpellSelKeyOwner[SPELLSEL_KEYS];
HCELFILE sghSpellSelIcons = 0;
static DWORD sgfSpellSelLeft = 0;
static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY);
static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY);
BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight);
static void __fastcall UISpellselDrawScrollHint(const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nCount, int nX, int nY);
void __fastcall UISpellselUseKey(int nKey);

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

	nClass = (int)D2CommonSkillsGetTypeCharClassRaw(ptSkillTxt->dwSkillId);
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
	if (!ptSkillTxt)
		return sgatSpellSelIcons[gbPlayerType].hCel;
	return UISpellselGetSkillIconCel(ptSkillTxt);
}

void __fastcall UISpellselSetLeftShown(DWORD dwValue)
{
	sgfSpellSelLeft = dwValue;
}

DWORD __fastcall UISpellselCalcIconMode(UNIT *ptUnit, DWORD dwSkill)
{
	DWORD dwState;

	dwState = D2CommonSkillsTestUsable(ptUnit, dwSkill);
	if (dwState)
		return (dwState == 6) ? 4 : 1;
	return 0;
}

void __fastcall UISpellselDrawSkillHint(SKILLSTXT *ptSkill, DWORD dwIconMode, DWORD dwLevel, int nCharges, int nX, int nY)
{
	DWORD dwColor;

	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		if (dwIconMode == 1)
		{
			dwColor = 1;
		}
		else
		{
			dwColor = 0;
		}
	}
	else
	{
		dwColor = 1;
	}
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		UISkillDescDrawButtonHint((int)ptSkill->dwSkillId, dwColor, (int)dwLevel, nCharges, nX, nY);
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
	pwszKey = (const Unicode *)UICmdTblFormatKeyShortName(dwCommand, 1);
	nWidth = D2WinFontGetTextWidth(pwszKey);
	if (nWidth > 40)
	{
		Unicode::strncpy(wszShort, pwszKey, 16);
		pwszKey = wszShort;
		pwszEnd = &wszShort[Unicode::strlen(wszShort)];
		do
		{
			pwszEnd--;
			pwszEnd->wChar = 0;
			nWidth = D2WinFontGetTextWidth(wszShort);
		} while (nWidth > 40);
	}
	if (nWidth > 13)
		nX += 13 - nWidth;
	D2WinFontDrawText(pwszKey, nX, nY, dwColor, 0);
}

void UISpellselDrawChargesText(Unicode *pwszText, int nX, int nY)
{
	int nLength;
	int nWidth;
	int nTextX;
	int nTextY;

	nLength = Unicode::strlen(pwszText);
	if (D2WinFontGetTextWidth(pwszText) > 40)
	{
		do
			pwszText[nLength--].wChar = 0;
		while (D2WinFontGetTextWidth(pwszText) > 40);
	}
	nTextX = nX + 4;
	nTextY = nY - 1;
	nWidth = D2WinFontGetTextWidth(pwszText);
	D2WinFontDrawText(pwszText, nTextX, nTextY, 3, 0);
}

void __fastcall UISpellselDrawSkillIcon(HCELFILE hCelFile, SKILLSTXT *ptSkill, int nOwner, int nCharges, DWORD dwIconMode, int nX, int nY, DWORD dwLeftSkill)
{
	D2CELCONTEXT tCelContext;
	char szCharges[16];
	DWORD dwFrame;
	DWORD dwMode;
	UNIT *ptPlayer;
	DWORD dwInventory;
	UNIT *ptItem;
	UNIT *ptOther;
	UNIT *ptSecond;

	dwFrame = ptSkill->iconcel;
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
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2gfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, dwMode);
	if (dwLeftSkill)
		UISpellselDrawLeftKeyNames(ptSkill, nOwner, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkill, nOwner, nX, nY);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (dwInventory = ptPlayer->ptInventory) != 0)
	{
		switch (ptSkill->dwSkillId)
		{
		case 2:
			ptItem = (UNIT *)D2CommonOrdinal10258(dwInventory);
			if (ptItem && D2CommonOrdinal10759((DWORD)ptItem) && D2CommonOrdinal10767((DWORD)ptItem))
				nCharges = D2CommonStatsUnitGetValue(ptItem, 70);
			break;
		case 4:
			ptItem = (UNIT *)D2CommonOrdinal10258(dwInventory);
			ptOther = (UNIT *)D2CommonOrdinal10257(dwInventory, 4);
			ptSecond = (UNIT *)D2CommonOrdinal10257(dwInventory, 5);
			if (ptItem == ptOther)
				ptOther = ptSecond;
			if (ptOther && D2CommonOrdinal10731((DWORD)ptOther, 45) && D2CommonOrdinal10759((DWORD)ptOther) && D2CommonOrdinal10767((DWORD)ptOther))
				nCharges = D2CommonStatsUnitGetValue(ptOther, 70);
			break;
		}
	}
	Unicode wszCharges[16];
	if (nCharges > 0)
	{
		D2LangUnicodetoUnicode(wszCharges, itoa(nCharges, szCharges, 10), 16);
		UISpellselDrawChargesText(wszCharges, nX, nY);
	}
}

static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY)
{
	if (sganKeySkill[0] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[0] == nOwner && sganKeySkill[0] != -1 && sganSpellKeyHand[0] == 1)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[1] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[1] == nOwner && sganKeySkill[1] != -1 && sganSpellKeyHand[1] == 1)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[2] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[2] == nOwner && sganKeySkill[2] != -1 && sganSpellKeyHand[2] == 1)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[3] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[3] == nOwner && sganKeySkill[3] != -1 && sganSpellKeyHand[3] == 1)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[4] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[4] == nOwner && sganKeySkill[4] != -1 && sganSpellKeyHand[4] == 1)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[5] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[5] == nOwner && sganKeySkill[5] != -1 && sganSpellKeyHand[5] == 1)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[6] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[6] == nOwner && sganKeySkill[6] != -1 && sganSpellKeyHand[6] == 1)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[7] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[7] == nOwner && sganKeySkill[7] != -1 && sganSpellKeyHand[7] == 1)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[8] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[8] == nOwner && sganKeySkill[8] != -1 && sganSpellKeyHand[8] == 1)
	{
		UISpellselWriteKeyLabel(46, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[9] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[9] == nOwner && sganKeySkill[9] != -1 && sganSpellKeyHand[9] == 1)
	{
		UISpellselWriteKeyLabel(47, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[10] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[10] == nOwner && sganKeySkill[10] != -1 && sganSpellKeyHand[10] == 1)
	{
		UISpellselWriteKeyLabel(48, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[11] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[11] == nOwner && sganKeySkill[11] != -1 && sganSpellKeyHand[11] == 1)
	{
		UISpellselWriteKeyLabel(49, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[12] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[12] == nOwner && sganKeySkill[12] != -1 && sganSpellKeyHand[12] == 1)
	{
		UISpellselWriteKeyLabel(50, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[13] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[13] == nOwner && sganKeySkill[13] != -1 && sganSpellKeyHand[13] == 1)
	{
		UISpellselWriteKeyLabel(51, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[14] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[14] == nOwner && sganKeySkill[14] != -1 && sganSpellKeyHand[14] == 1)
	{
		UISpellselWriteKeyLabel(52, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[15] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[15] == nOwner && sganKeySkill[15] != -1 && sganSpellKeyHand[15] == 1)
	{
		UISpellselWriteKeyLabel(53, nX + 34, nY - 35, 4);
	}
}

static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY)
{
	if (sganKeySkill[0] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[0] == nOwner && sganKeySkill[0] != -1 && sganSpellKeyHand[0] == 0)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[1] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[1] == nOwner && sganKeySkill[1] != -1 && sganSpellKeyHand[1] == 0)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[2] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[2] == nOwner && sganKeySkill[2] != -1 && sganSpellKeyHand[2] == 0)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[3] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[3] == nOwner && sganKeySkill[3] != -1 && sganSpellKeyHand[3] == 0)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[4] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[4] == nOwner && sganKeySkill[4] != -1 && sganSpellKeyHand[4] == 0)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[5] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[5] == nOwner && sganKeySkill[5] != -1 && sganSpellKeyHand[5] == 0)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[6] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[6] == nOwner && sganKeySkill[6] != -1 && sganSpellKeyHand[6] == 0)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[7] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[7] == nOwner && sganKeySkill[7] != -1 && sganSpellKeyHand[7] == 0)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[8] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[8] == nOwner && sganKeySkill[8] != -1 && sganSpellKeyHand[8] == 0)
	{
		UISpellselWriteKeyLabel(46, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[9] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[9] == nOwner && sganKeySkill[9] != -1 && sganSpellKeyHand[9] == 0)
	{
		UISpellselWriteKeyLabel(47, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[10] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[10] == nOwner && sganKeySkill[10] != -1 && sganSpellKeyHand[10] == 0)
	{
		UISpellselWriteKeyLabel(48, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[11] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[11] == nOwner && sganKeySkill[11] != -1 && sganSpellKeyHand[11] == 0)
	{
		UISpellselWriteKeyLabel(49, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[12] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[12] == nOwner && sganKeySkill[12] != -1 && sganSpellKeyHand[12] == 0)
	{
		UISpellselWriteKeyLabel(50, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[13] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[13] == nOwner && sganKeySkill[13] != -1 && sganSpellKeyHand[13] == 0)
	{
		UISpellselWriteKeyLabel(51, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[14] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[14] == nOwner && sganKeySkill[14] != -1 && sganSpellKeyHand[14] == 0)
	{
		UISpellselWriteKeyLabel(52, nX + 34, nY - 35, 4);
	}
	if (sganKeySkill[15] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[15] == nOwner && sganKeySkill[15] != -1 && sganSpellKeyHand[15] == 0)
	{
		UISpellselWriteKeyLabel(53, nX + 34, nY - 35, 4);
	}
}

void __fastcall UISpellselDrawListSkillIcon(const SKILLSTXT *ptSkillTxt, int nOwner, int nCharges, DWORD dwMode, int nX, int nY, DWORD fLeft)
{
	D2CELCONTEXT tCelContext;
	char szCharges[16];
	HCELFILE hCelFile;
	DWORD dwFrame;
	DWORD dwDrawMode;

	hCelFile = UISpellselGetSkillIconCel(ptSkillTxt);
	dwFrame = ptSkillTxt->iconcel;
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
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2gfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, dwDrawMode);
	if (fLeft)
		UISpellselDrawLeftKeyNames(ptSkillTxt, nOwner, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkillTxt, nOwner, nX, nY);
	Unicode wszCharges[16];
	if (nCharges > 0)
	{
		D2LangUnicodetoUnicode(wszCharges, itoa(nCharges, szCharges, 10), 16);
		UISpellselDrawChargesText(wszCharges, nX, nY);
	}
}

void __fastcall UISpellselDrawLeftHand(void);
void __fastcall UISpellselDrawRightHand(BOOL fNoDraw);
void __fastcall UISpellselDrawLeftHints(void);
void __fastcall UISpellselDrawRightHints(void);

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

void __fastcall UISpellselDrawLeftHand(void)
{
	int nX0, nX1, nX2, nX3, nX4;
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nY;
	int nRow;
	int nPass;
	int nOwner;
	int nCharges;
	BOOL fItem;

	if (!sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nRow = 0;
	sgtSpellList.bCount = 0;
	nY = gnScreenHeight - 86;
	nX0 = 80;
	nX1 = 80;
	nX2 = 80;
	nX3 = 80;
	nX4 = 80;
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = D2CommonUnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = D2CommonSkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->leftskl)
				continue;
			if (ptSkillTxt->Passive)
				continue;
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
				continue;
			nCharges = 0;
			nOwner = -1;
			fItem = D2CommonOrdinal10955(hSkill, (DWORD)&nOwner, 0, 0, (DWORD)&nCharges);
			if (nPass < 4)
			{
				if (fItem)
					continue;
				if (nPass != ptSkillTxt->skillpage)
					continue;
			}
			else if (!fItem)
				continue;
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			if (nRow < nPass)
			{
				nY -= 48;
				nRow = nPass;
			}
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId == 5 || (int)ptSkillTxt->dwSkillId >= 6)
					break;
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX0, nY, 1);
				sgtSpellList.anX[sgtSpellList.bCount] = nX0;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX0 += 48;
				break;
			case 1:
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX1, nY, 1);
				sgtSpellList.anX[sgtSpellList.bCount] = nX1;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX1 += 48;
				sganRowY[0] = nY;
				break;
			case 2:
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX2, nY, 1);
				sgtSpellList.anX[sgtSpellList.bCount] = nX2;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX2 += 48;
				sganRowY[1] = nY;
				break;
			case 3:
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX3, nY, 1);
				sgtSpellList.anX[sgtSpellList.bCount] = nX3;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX3 += 48;
				sganRowY[2] = nY;
				break;
			case 4:
				UISpellselDrawListSkillIcon(ptSkillTxt, nOwner, nCharges, dwMode, nX4, nY, 1);
				sgtSpellList.anX[sgtSpellList.bCount] = nX4;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX4 += 48;
				sganRowY[3] = nY;
				break;
			}
		}
	}
}

void __fastcall UISpellselDrawRightHand(BOOL fNoDraw)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3, nX4;
	int nY;
	int nRow;
	int nPass;
	int nOwner;
	int nCharges;
	BOOL fItem;
	BOOL fScroll217, fScroll219;

	if (sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nRow = 0;
	fScroll217 = FALSE;
	fScroll219 = FALSE;
	nY = gnScreenHeight - 86;
	nX0 = gnScreenWidth - 128;
	nX1 = gnScreenWidth - 128;
	nX2 = gnScreenWidth - 128;
	nX3 = gnScreenWidth - 128;
	nX4 = gnScreenWidth - 128;
	sgtSpellList.bCount = 0;
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = D2CommonUnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = D2CommonSkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->Passive)
				continue;
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
				continue;
			nCharges = 0;
			nOwner = -1;
			fItem = D2CommonOrdinal10955(hSkill, (DWORD)&nOwner, 0, 0, (DWORD)&nCharges);
			if (!fItem && (int)D2CommonSkillsGetNodeCount(hSkill) > 0 && (int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
				fItem = TRUE;
			if (nPass < 4)
			{
				if (fItem)
					continue;
				if (nPass != ptSkillTxt->skillpage)
					continue;
			}
			else if (!fItem)
				continue;
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			if (nRow < nPass)
			{
				nY -= 48;
				nRow = nPass;
			}
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId >= 6)
					break;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX0, nY, 0);
				sgtSpellList.anX[sgtSpellList.bCount] = nX0;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX0 -= 48;
				break;
			case 1:
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX1, nY, 0);
				sgtSpellList.anX[sgtSpellList.bCount] = nX1;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX1 -= 48;
				sganRowY[0] = nY;
				break;
			case 2:
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX2, nY, 0);
				sgtSpellList.anX[sgtSpellList.bCount] = nX2;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX2 -= 48;
				sganRowY[1] = nY;
				break;
			case 3:
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX3, nY, 0);
				sgtSpellList.anX[sgtSpellList.bCount] = nX3;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX3 -= 48;
				sganRowY[2] = nY;
				break;
			case 4:
				switch (ptSkillTxt->dwSkillId)
				{
				case 217:
					if (fScroll217)
						continue;
					fScroll217 = TRUE;
					break;
				case 219:
					if (fScroll219)
						continue;
					fScroll219 = TRUE;
					break;
				}
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, nOwner, nCharges, dwMode, nX4, nY, 0);
				sgtSpellList.anX[sgtSpellList.bCount] = nX4;
				sgtSpellList.anY[sgtSpellList.bCount] = nY;
				sgtSpellList.anSkill[sgtSpellList.bCount] = (int)D2CommonSkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellList.anOwner[sgtSpellList.bCount], 0, 0, 0);
				sgtSpellList.dwMode = dwMode;
				sgtSpellList.bCount++;
				nX4 -= 48;
				sganRowY[3] = nY;
				break;
			}
		}
	}
}

void __fastcall UISpellselDrawLeftHints(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3, nX4;
	int nY0, nY1, nY2, nY3, nY4;
	int nPass;
	int nLevel;
	int nCharges;
	BOOL fItem;

	if (!sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nX0 = 80;
	nX1 = 80;
	nX2 = 80;
	nX3 = 80;
	nY0 = gnScreenHeight - 86;
	nY1 = sganRowY[0];
	nY2 = sganRowY[1];
	nX4 = 80;
	nY3 = sganRowY[2];
	nY4 = sganRowY[3];
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = D2CommonUnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = D2CommonSkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->leftskl)
			{
				continue;
			}
			if (ptSkillTxt->Passive)
			{
				continue;
			}
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
			{
				continue;
			}
			nLevel = 0;
			nCharges = 0;
			fItem = D2CommonOrdinal10955(hSkill, 0, 0, (DWORD)&nLevel, (DWORD)&nCharges);
			if (nPass < 4)
			{
				if (fItem)
				{
					continue;
				}
				if (nPass != ptSkillTxt->skillpage)
				{
					continue;
				}
			}
			else if (!fItem)
			{
				continue;
			}
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId >= 6)
					break;
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, 0, 0, nX0, nY0);
				nX0 += 48;
				break;
			case 1:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, D2CommonSkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX1, nY1);
				nX1 += 48;
				break;
			case 2:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, D2CommonSkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX2, nY2);
				nX2 += 48;
				break;
			case 3:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, D2CommonSkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX3, nY3);
				nX3 += 48;
				break;
			case 4:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, nLevel, nCharges, nX4, nY4);
				nX4 += 48;
				break;
			}
		}
	}
}

BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

void __fastcall UISpellselDrawRightHints(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3, nX4;
	int nY0, nY1, nY2, nY3, nY4;
	int nPass;
	int nLevel;
	int nCharges;
	int nCount;
	BOOL fItem;
	BOOL fScroll217, fScroll219;

	if (sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nX0 = gnScreenWidth - 128;
	nX1 = gnScreenWidth - 128;
	nX2 = gnScreenWidth - 128;
	nX3 = gnScreenWidth - 128;
	nX4 = gnScreenWidth - 128;
	nY0 = gnScreenHeight - 86;
	nY1 = sganRowY[0];
	nY2 = sganRowY[1];
	nY3 = sganRowY[2];
	nY4 = sganRowY[3];
	nLevel = 0;
	fScroll217 = FALSE;
	fScroll219 = FALSE;
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = D2CommonUnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = D2CommonSkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
			nCount = 0;
			if (ptSkillTxt->Passive)
			{
				continue;
			}
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
			{
				continue;
			}
			nLevel = 0;
			nCharges = 0;
			fItem = D2CommonOrdinal10955(hSkill, 0, 0, (DWORD)&nLevel, (DWORD)&nCharges);
			if (!fItem && (nCount = (int)D2CommonSkillsGetNodeCount(hSkill)) > 0 && (int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
				fItem = TRUE;
			if (nPass < 4)
			{
				if (fItem)
				{
					continue;
				}
				if (nPass != ptSkillTxt->skillpage)
				{
					continue;
				}
			}
			else if (!fItem)
			{
				continue;
			}
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId >= 6)
					break;
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, nLevel, 0, nX0, nY0);
				nX0 -= 48;
				break;
			case 1:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, D2CommonSkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX1, nY1);
				nX1 -= 48;
				break;
			case 2:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, D2CommonSkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX2, nY2);
				nX2 -= 48;
				break;
			case 3:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, D2CommonSkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX3, nY3);
				nX3 -= 48;
				break;
			case 4:
				switch (ptSkillTxt->dwSkillId)
				{
				case 217:
					if (fScroll217)
					{
						continue;
					}
					fScroll217 = TRUE;
					break;
				case 219:
					if (fScroll219)
					{
						continue;
					}
					fScroll219 = TRUE;
					break;
				}
				if (!nCount)
					UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, nLevel, nCharges, nX4, nY4);
				else
					UISpellselDrawScrollHint(ptSkillTxt, dwMode, nCount, nX4, nY4);
				nX4 -= 48;
				break;
			}
		}
	}
}

static void __fastcall UISpellselDrawScrollHint(const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nCount, int nX, int nY)
{
	char szCount[12];
	const WORD *pwszBreak;
	DWORD dwColor;
	DWORD dwString;
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY)
		dwColor = (dwMode == 1);
	else
		dwColor = 1;
	dwString = 0;
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (!(nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY))
		return;
	switch (ptSkillTxt->dwSkillId)
	{
	case 217:
		dwString = 4997;
		break;
	case 218:
		dwString = 5001;
		break;
	case 219:
		dwString = 5005;
		break;
	case 220:
		dwString = 5009;
		break;
	}
	pwszBreak = (const WORD *)D2LangStrGetStringByIndex(3998);
	Unicode wszText[256];
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString + 1));
	D2LangUnicodestrcat(wszText, pwszBreak);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4188));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3997));
	Unicode wszCount[10];
	wsprintfA(szCount, "%i", nCount);
	D2LangUnicodetoUnicode(wszCount, szCount, 9);
	D2LangUnicodestrcat(wszText, wszCount);
	D2LangUnicodestrcat(wszText, pwszBreak);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2WinFontSetHoverText(wszText, nX, nY - 50, dwColor, 1);
}

DWORD __fastcall UISpellselGetNumScrollIdentify(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = D2CommonUnitGetFirstSkill(UnitGetPlayer());
#line 1034
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
		nCount = (int)D2CommonSkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 217)
			return (DWORD)nCount;
		hSkill = D2CommonSkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

DWORD __fastcall UISpellselGetNumScrollTownportal(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = D2CommonUnitGetFirstSkill(UnitGetPlayer());
#line 1060
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
		nCount = (int)D2CommonSkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 219)
			return (DWORD)nCount;
		hSkill = D2CommonSkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

DWORD __fastcall UISpellselGetNumBookIdentify(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = D2CommonUnitGetFirstSkill(UnitGetPlayer());
#line 1086
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
		nCount = (int)D2CommonSkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 218)
			return (DWORD)nCount;
		hSkill = D2CommonSkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

DWORD __fastcall UISpellselGetNumBookTownportal(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = D2CommonUnitGetFirstSkill(UnitGetPlayer());
#line 1112
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
		nCount = (int)D2CommonSkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 220)
			return (DWORD)nCount;
		hSkill = D2CommonSkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

void __stdcall UISpellselOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *hUnit;
	DWORD hSkill;
	int nY;
	BOOL fChosen;
	int nCharges;
	int i;

	hUnit = UnitGetPlayer();
#line 1139
	D2ASSERT(hUnit);
	nY = (int)CursorGetY();
	fChosen = FALSE;
	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (!UISpellselTestPointerInBox(sgtSpellList.anX[i], sgtSpellList.anY[i], 48, 48))
			continue;
		hSkill = D2CommonOrdinal10949((DWORD)UnitGetPlayer(), (DWORD)sgtSpellList.anSkill[i], (DWORD)sgtSpellList.anOwner[i]);
		if (D2CommonOrdinal10957(hSkill) != -1 && D2CommonOrdinal10955(hSkill, 0, 0, 0, (DWORD)&nCharges) && nCharges <= 0)
		{
			if (UIGetState(3))
				UIChangeState(3, 1, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			StormSMsgBreakHandlerChain(ptMsg);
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
	StormSMsgBreakHandlerChain(ptMsg);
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
		if (sganKeySkill[nKey] != -1 && sganSpellKeyHand[nKey] == 0)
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

void __fastcall UISpellselUnbindSkillKeys(const SKILLSTXT *ptSkillTxt, int nCount);

void __fastcall UISpellselUnbindEmptyScrollKeys(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = D2CommonUnitGetFirstSkill(UnitGetPlayer());
#line 1323
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
		if ((int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
		{
			nCount = (int)D2CommonSkillsGetNodeCount(hSkill);
			switch (ptSkillTxt->dwSkillId)
			{
			case 217:
				UISpellselUnbindSkillKeys(ptSkillTxt, nCount);
				break;
			case 219:
				UISpellselUnbindSkillKeys(ptSkillTxt, nCount);
				break;
			}
		}
		hSkill = D2CommonSkillsNodeGetNext(hSkill);
	}
	while (hSkill);
}

void __fastcall UISpellselUnbindSkillKeys(const SKILLSTXT *ptSkillTxt, int nCount)
{
	int nKey;

	for (int i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (sgtSpellList.anSkill[i] != (int)ptSkillTxt->dwSkillId)
		{
			continue;
		}
		for (int j = 0; j < SPELLSEL_KEYS; j++)
		{
			if (sganKeySkill[j] != sgtSpellList.anSkill[i])
			{
				continue;
			}
			if (nCount <= 0)
			{
				sganKeySkill[j] = -1;
				sganSpellKeyHand[j] = -1;
				sganSpellSelKeyOwner[j] = -1;
				nKey = (j << 16) + 65535;
				MsgSendCommandTwoDwords(81, nKey, (DWORD)-1);
			}
		}
	}
}

void __fastcall UISpellselBindKeyAtPointer(int nKey)
{
	int i, j;

	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (!UISpellselTestPointerInBox(sgtSpellList.anX[i], sgtSpellList.anY[i], 48, 48))
			continue;
		if (sganKeySkill[nKey] != -1)
			MsgSendCommandTwoDwords(81, (nKey << 16) + 65535, (DWORD)-1);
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
				MsgSendCommandTwoDwords(81, (j << 16) + 65535, (DWORD)-1);
			}
		}
	}
}

void __fastcall UISpellselUseKey(int nKey)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	int nCharges;

	if (sganKeySkill[nKey] == -1)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hSkill = D2CommonOrdinal10949((DWORD)ptPlayer, (DWORD)sganKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
	if (!hSkill)
		return;
	if (D2CommonOrdinal10957(hSkill) != -1 && D2CommonOrdinal10955(hSkill, 0, 0, 0, (DWORD)&nCharges) && nCharges <= 0)
		return;
	sgnLastKey = nKey;
	MsgSendCommandTwoDwords(60, sganKeySkill[nKey] + (sganSpellKeyHand[nKey] ? 0x80000000 : 0), sganSpellSelKeyOwner[nKey]);
	if (sganSpellKeyHand[nKey])
		D2CommonSkillsCacheLeftSkillRaw((DWORD)ptPlayer, (DWORD)sganKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
	else
		D2CommonSkillsCacheRightSkillRaw((DWORD)ptPlayer, (DWORD)sganKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
}

void __fastcall UISpellselSetKeyBinding(DWORD dwKey, int nSkill, DWORD dwHand, int nOwner)
{
	sganKeySkill[dwKey] = nSkill;
	sganSpellKeyHand[dwKey] = (int)dwHand;
	sganSpellSelKeyOwner[dwKey] = nOwner;
}

void __fastcall UISpellselBindFreeKeys(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nKey;
	int i;

	ptPlayer = UnitGetPlayer();
	hSkill = D2CommonUnitGetFirstSkill(ptPlayer);
	D2ASSERT(hSkill);
	nKey = 0;
	for (i = 0; i < 40; i++)
	{
		if (sgtSpellList.anSkill[i] < 6 || sgtSpellList.anSkill[i] >= 217)
			continue;
		for (hSkill = D2CommonUnitGetFirstSkill(ptPlayer); hSkill; hSkill = D2CommonSkillsNodeGetNext(hSkill))
		{
			ptSkillTxt = (const SKILLSTXT *)D2CommonSkillsGetNodeTypeRecord(hSkill);
			if (sgtSpellList.anSkill[i] != (int)ptSkillTxt->dwSkillId)
				continue;
			if (ptSkillTxt->Passive)
				continue;
			if (nKey > 7)
				continue;
			if (nKey < 8 && sganKeySkill[nKey] == -1)
			{
				sganKeySkill[nKey] = sgtSpellList.anSkill[i];
				if (!sgfSpellSelLeft)
					sganSpellKeyHand[nKey] = 0;
				else
					sganSpellKeyHand[nKey] = 1;
				MsgSendCommandThreeWords(81, (WORD)nKey, (WORD)sganKeySkill[nKey], (WORD)sganSpellKeyHand[nKey]);
			}
			nKey++;
		}
	}
}