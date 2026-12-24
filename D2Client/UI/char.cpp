/* The statement logic of UICharCalcWeaponBlock, UICharDrawBeHitHint, UICharCalcChanceToBeHit, UICharCalcChanceToHit, UICharDraw and UICharOnLButtonUp follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\char.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "D2Macros.h"
#include "D2Lang.h"

#define NUM_DIFFICULTY_LEVELS	3

#include "UI/char.h"

#pragma pack(push, 1)

struct CHARHITHINT
{
 	int			nBoxX;
 	int			nBoxY;
 	int			nTitleX;
 	int			nTitleY;
 	int			nTextX;
 	int			nTextY;
};

#pragma pack(pop)

static CHARLABEL sgatCharLabels[15] =
{
	{ 11, 44, 52, 4057, 6 },
	{ 65, 44, 180, 4058, 11 },
	{ 193, 44, 308, 4059, 11 },
	{ 10, 97, 73, 4060, 9 },
	{ 10, 160, 73, 4062, 10 },
	{ 174, 207, 268, 4064, 8 },
	{ 10, 245, 73, 4066, 9 },
	{ 174, 245, 228, 4067, 8 },
	{ 174, 269, 228, 4068, 5 },
	{ 10, 307, 73, 4069, 7 },
	{ 174, 307, 228, 4070, 5 },
	{ 190, 346, 268, 4071, 5 },
	{ 190, 370, 268, 4072, 5 },
	{ 190, 395, 268, 4073, 10 },
	{ 190, 419, 268, 4074, 7 },
};
struct CHARSHEETROW
{
	int nLeft;
	int nY;
	int nRight;
	DWORD dwStat;
};
static CHARSHEETROW sgatCharStats[18] =
{
	{ 13, 59, 53, 12 },
	{ 67, 59, 180, 13 },
	{ 195, 59, 308, 30 },
	{ 77, 99, 112 },
	{ 77, 161, 112, 2 },
	{ 273, 209, 307, 31 },
	{ 77, 247, 112, 3 },
	{ 232, 246, 267, 11 },
	{ 273, 246, 308, 10 },
	{ 232, 270, 267, 7 },
	{ 273, 270, 308, 6 },
	{ 77, 308, 112, 1 },
	{ 232, 308, 267, 9 },
	{ 273, 308, 308, 8 },
	{ 273, 348, 307, 39 },
	{ 273, 372, 307, 43 },
	{ 273, 396, 307, 41 },
	{ 273, 420, 307, 45 },
};
static CHARSTATBUTTON sgatCharStatButtons[4] = { { 117, 105 }, { 117, 167, 0, 2 }, { 117, 253, 0, 3 }, { 117, 315, 0, 1 } };
static DWORD sgdwChar1013bb60 = 0;
static DWORD sgdwCharUnused1013bb64 = 0;   /* STAND-IN: dead data */
static DWORD sgdwChar1013bb68 = 0;
static BYTE sgbChar1013bb6c = 0;

#define CHAR_X(x)	((x) + gnUiPanelX)
#define CHAR_Y(y)	((y) + gnScreenHeight + gnUiPanelY - 480)

static const CHARHITHINT sgatCharHitHints[2] =
{
	{ 154, 115, 159, 128, 159, 140 },
	{ 154, 130, 159, 143, 159, 155 },
};

void __fastcall UICharDrawTextCentered(int nLeft, int nY, int nRight, const Unicode *pwszText, DWORD dwColor)
{
	int nSpan;
	int nWidth;

	nSpan = nRight - nLeft + 1;
	nWidth = D2WinFontGetTextWidth(pwszText);
	if (nWidth < nSpan)
		nLeft += (nSpan - nWidth) >> 1;
	D2WinFontDrawText(pwszText, nLeft, nY, dwColor, 0);
}

BOOL __fastcall UICharSplitText(Unicode *pwszText, Unicode **ppwszSecond)
{
	Unicode *pwsz;
	int nLength;
	int i;

	pwsz = pwszText;
	*ppwszSecond = NULL;
	nLength = Unicode::strlen(pwszText);
	for (i = 0; *pwsz; pwsz++, i++)
	{
		if (*pwsz == '\n')
		{
			pwszText[i] = 0;
			if (i >= nLength)
				return FALSE;
			*ppwszSecond = pwsz + 1;
			return TRUE;
		}
	}
	return FALSE;
}

static int __fastcall UICharCalcChanceToHit(int nToHit);
int __fastcall UICharCalcWeaponBlock(UNIT *ptUnit);

static inline void UICharDrawHitHint(int nCursorX, int nCursorY, int nHitLeft, int nHitRight)
{
	Unicode wszHint[128];
	MONSTATS *ptStats;
	int nHint;
	int nClass;
	int nHit;
	BOOL fOverLeft, fOverRight;
	int nX, nY;

	UIPartySetHintFrameColorBlack();
	fOverLeft = FALSE;
	fOverRight = FALSE;
	if (nCursorX >= CHAR_X(162) && nCursorX <= CHAR_X(320) && nCursorY >= CHAR_Y(146) && nCursorY <= CHAR_Y(165))
		fOverLeft = TRUE;
	else if (nCursorX >= CHAR_X(162) && nCursorX <= CHAR_X(320) && nCursorY >= CHAR_Y(172) && nCursorY <= CHAR_Y(191))
		fOverRight = TRUE;
	if (!nHitLeft)
		fOverLeft = FALSE;
	if (!nHitRight)
		fOverRight = FALSE;
	if (fOverLeft)
	{
		nHint = 0;
		nHit = nHitLeft;
	}
	else if (fOverRight)
	{
		nHint = 1;
		nHit = nHitRight;
	}
	else
		return;
	{
		if (nHit < 5)
			nHit = 5;
		else if (nHit > 95)
			nHit = 95;
		GfxDrawRect(CHAR_X(sgatCharHitHints[nHint].nBoxX), CHAR_Y(sgatCharHitHints[nHint].nBoxY), 155, 30, sgbChar1013bb6c, 2);
		nX = CHAR_X(sgatCharHitHints[nHint].nTitleX);
		nY = CHAR_Y(sgatCharHitHints[nHint].nTitleY);
		D2WinFontDrawText(StrGetStringByIndex(4159), nX, nY, 0, 0);
		nClass = SelectGetMonsterClass();
		ptStats = DataTblsGetMonStats(nClass);
#line 236
		D2ASSERT(ptStats);
		Unicode::sprintf(128, wszHint, StrGetStringByIndex(10103), StrGetStringByIndex(ptStats->NameStr), nHit);
		D2WinFontDrawText(wszHint, CHAR_X(sgatCharHitHints[nHint].nTextX), CHAR_Y(sgatCharHitHints[nHint].nTextY), 0, 0);
	}
}

static inline void UICharDrawBeHitHint(int nCursorX, int nCursorY, int nBeHit)
{
	UNIT *ptPlayer;
	MONSTATS *ptStats;
	DWORD dwWeaponClass;
	int nBlock;

	if (nBeHit < 5)
		nBeHit = 5;
	else if (nBeHit > 95)
		nBeHit = 95;
	Unicode wszHint[128];
	if (nCursorX >= CHAR_X(173) && nCursorX <= CHAR_X(311) && nCursorY >= CHAR_Y(194) && nCursorY <= CHAR_Y(213))
	{
		ptPlayer = UnitGetPlayer();
		nBlock = UnitCalcBlockChance(ptPlayer, GameIsExpansion());
		if (nBlock <= 0)
		{
			nBlock = UICharCalcWeaponBlock(ptPlayer);
			if (nBlock > 0)
			{
				COMPOSITGetUnitWeaponClass(ptPlayer, ptPlayer->ptInventory, &dwWeaponClass, -1, TRUE);
				if (dwWeaponClass != 13)
					nBlock = 0;
			}
		}
		ptStats = DataTblsGetMonStats(SelectGetLiveMonsterClass());
#line 348
		D2ASSERT(ptStats);
		if (nBlock)
			Unicode::sprintf(128, wszHint, StrGetStringByIndex(10105), nBlock, nBeHit, StrGetStringByIndex(ptStats->NameStr), nBeHit);
		else
			Unicode::sprintf(128, wszHint, StrGetStringByIndex(10104), StrGetStringByIndex(ptStats->NameStr), nBeHit);
		D2WinFontDrawBoxedText(wszHint, CHAR_X(139), CHAR_Y(165), sgbChar1013bb6c, 2, 0);
	}
}

static inline int UICharCalcChanceToBeHit(void)
{
	UNIT *ptUnit;
	MONSTATS *ptStats;
	MONSTERLEVELSTATS tStats;
	int nBeHit;
	int nDefence;
	int nToHit;
	int nDifficultyLevel;
	int nMonsterLevel;
	int nClass;

	ptUnit = UnitGetPlayer();
	nBeHit = 100;
	nDefence = UnitCalcArmorClassWithBonus(ptUnit);
	nDefence += StatsUnitGetValue(ptUnit, 33, 0);
	nDifficultyLevel = GameGetDifficulty();
#line 470
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nClass = SelectGetLiveMonsterClass();
	ptStats = DataTblsGetMonStats(nClass);
	if (!ptStats)
		return 0;
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(nClass, GameIsLadder(), nDifficultyLevel, ptStats->Level[nDifficultyLevel], 8, &tStats);
	nToHit = tStats.nTH;
	if (!nToHit)
	{
		memset(&tStats, 0, sizeof(tStats));
		MonsterTblsCalcLevelStats(nClass, GameIsLadder(), nDifficultyLevel, ptStats->Level[nDifficultyLevel], 16, &tStats);
		nToHit = tStats.nTH;
		if (!nToHit)
		{
			memset(&tStats, 0, sizeof(tStats));
			MonsterTblsCalcLevelStats(nClass, GameIsLadder(), nDifficultyLevel, ptStats->Level[nDifficultyLevel], 32, &tStats);
			nToHit = tStats.nTH;
		}
	}
	if (ptStats->bAlign != 1 && !GameIsExpansion() && GameGetDifficulty())
		nToHit = nToHit * 10 / 15;
	if (nDefence < 0)
	{
		nToHit -= nDefence;
		nDefence = 0;
	}
	if (nToHit < 0)
	{
		nDefence -= nToHit;
		nToHit = 0;
	}
	if (nToHit || nDefence)
		nBeHit = nToHit * 100 / (nToHit + nDefence);
	nMonsterLevel = ptStats->Level[nDifficultyLevel];
	nBeHit = nBeHit * nMonsterLevel * 2 / (StatsUnitGetValue(ptUnit, 12, 0) + nMonsterLevel);
	return nBeHit;
}

void __fastcall UICharDraw(void)
{
	D2CELCONTEXT tCelContext;
	char szNumber[128];

	UNIT *ptPlayer;
	DWORD dwColor;
	int nCursorX, nCursorY;
	const Unicode *pwszText;
	Unicode *pwszSecond;
	int nHitLeft, nHitRight;
	int nBeHit;
	const char *pszName;
	DWORD dwColumns;
	int nLength;
	int nWidth;
	int nHeight;
	int nX, nY;
	int nRight;
	UNIT *ptUnit;
	int nValue;
	int nBase;
	int nLevel;
	int nClass;
	int *pnPenalty;
	int nMaxResist;
	BOOL fSmall;
	BOOL fDrawn;
	DWORD dwFont;
	int i;

	ptPlayer = UnitGetPlayer();
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	dwColor = 0;
	tCelContext.hCelFile = sghPanelInvChar;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, CHAR_Y(256), -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, CHAR_X(256), CHAR_Y(256), -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, CHAR_Y(432), -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, CHAR_X(256), CHAR_Y(432), -1, 5, 0);
	nCursorX = CursorGetX();
	nCursorY = CursorGetY();
	Unicode wszUnused[50];
	if (nCursorX >= CHAR_X(128) && nCursorX <= CHAR_X(160) && nCursorY >= CHAR_Y(388) && nCursorY <= CHAR_Y(420))
		D2WinFontSetHoverText(StrGetStringByIndex(4144), CHAR_X(143), CHAR_Y(385), 0, 1);
	if (StatsUnitGetBaseValue(ptPlayer, 4, 0))
	{
		tCelContext.hCelFile = sghPanelSkillPoints;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, CHAR_X(3), CHAR_Y(364), -1, 5, 0);
		Unicode wszPoints[10];
		char szPoints[12];

		D2WinFontSet(6);
		pwszText = StrGetStringByIndex(4075);
		UICharDrawTextCentered(CHAR_X(11), CHAR_Y(355), CHAR_X(88), pwszText, 1);
		pwszText = StrGetStringByIndex(4076);
		UICharDrawTextCentered(CHAR_X(11), CHAR_Y(363), CHAR_X(88), pwszText, 1);
		wsprintfA(szPoints, "%i", StatsUnitGetBaseValue(ptPlayer, 4, 0));
		D2WinFontSet(1);
		Unicode::win2Unicode(wszPoints, szPoints, 9);
		UICharDrawTextCentered(CHAR_X(92), CHAR_Y(360), CHAR_X(127), wszPoints, 0);
	}
	if (StatsUnitGetBaseValue(ptPlayer, 4, 0))
	{
		for (i = 0; i < 4; i++)
		{
			tCelContext.hCelFile = sghLevelSocket;
			nX = CHAR_X(sgatCharStatButtons[i].nX);
			nY = CHAR_Y(sgatCharStatButtons[i].nY);
			tCelContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tCelContext, nX + 5, nY + 5, -1, 5, 0);
			tCelContext.hCelFile = sghLevelButton;
			tCelContext.dwFrame = sgatCharStatButtons[i].fPressed != 0;
			D2GfxScaleDrawCel(&tCelContext, nX + 8, nY + 1, -1, 5, 0);
		}
	}
	D2WinFontSet(6);
	for (i = 0; i < sizeof(sgatCharLabels) / sizeof(sgatCharLabels[0]); i++)
	{
		Unicode wszLabel[100];

		Unicode::strncpy(wszLabel, StrGetStringByIndex(sgatCharLabels[i].wString), 99);
		wszLabel[99].wUnit = 0;
		nX = CHAR_X(sgatCharLabels[i].nLeft);
		nRight = CHAR_X(sgatCharLabels[i].nRight);
		nY = CHAR_Y(sgatCharLabels[i].nY);
		if (UICharSplitText(wszLabel, &pwszSecond))
		{
			UICharDrawTextCentered(nX, nY - 4, nRight, wszLabel, 0);
			UICharDrawTextCentered(nX, nY + 4, nRight, pwszSecond, 0);
		}
		else
			UICharDrawTextCentered(nX, nY, nRight, wszLabel, 0);
	}
	UISkillDescDrawSheetSkills(ptPlayer);
	D2WinFontSet(0);
	nHitLeft = UICharCalcChanceToHit(UISkillDescCalcSheetRating(ptPlayer, TRUE));
	nHitRight = UICharCalcChanceToHit(UISkillDescCalcSheetRating(ptPlayer, FALSE));
	nBeHit = UICharCalcChanceToBeHit();
	UICharDrawHitHint(nCursorX, nCursorY, nHitLeft, nHitRight);
	UICharDrawBeHitHint(nCursorX, nCursorY, nBeHit);
	D2WinFontSet(1);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (sgdwChar1013bb68 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, CHAR_X(128), CHAR_Y(420), -1, 5, 0);
	Unicode wszNumber[128];

	if (UnitGetType(ptPlayer) == UNIT_PLAYER)
	{
		pwszText = (const Unicode *)DataTblsGetCharStats(ptPlayer->dwClassId);
		UICharDrawTextCentered(CHAR_X(193), CHAR_Y(25), CHAR_X(310), pwszText, 0);
		pszName = RosterGetPlayerName(ptPlayer);
		nLength = strlen(pszName);
		dwColumns = Unicode::unicodenwidth(pszName, nLength) + 1;
		if (dwColumns > 11)
		{
			if (dwColumns >= 14)
				D2WinFontSet(6);
			else
				D2WinFontSet(0);
		}
		Unicode::win2Unicode(wszNumber, pszName, 128);
		UICharDrawTextCentered(CHAR_X(13), CHAR_Y(25), CHAR_X(160), wszNumber, 0);
		D2WinFontSet(1);
	}
	for (i = 0; i < sizeof(sgatCharStats) / sizeof(sgatCharStats[0]); i++)
	{
		fSmall = FALSE;
		fDrawn = FALSE;
		nValue = StatsUnitGetValue(ptPlayer, sgatCharStats[i].dwStat, 0);
		nBase = StatsUnitGetBaseValue(ptPlayer, sgatCharStats[i].dwStat, 0);
		switch (sgatCharStats[i].dwStat)
		{
		case 7:
			if (nValue > nBase)
				dwColor = 3;
			else if (nValue < nBase)
				dwColor = 1;
			nValue >>= 8;
			wsprintfA(szNumber, "%ld", nValue);
			fSmall = TRUE;
			break;
		case 6:
			nValue >>= 8;
			ptUnit = UnitGetPlayer();
			if (ptUnit && ptUnit->eType == UNIT_PLAYER && ptUnit->dwMode != 17 && nValue >= 0 && nValue <= 1)
				nValue = 1;
			wsprintfA(szNumber, "%ld", nValue);
			fSmall = TRUE;
			break;
		case 9:
			if (nValue > nBase)
				dwColor = 3;
			else if (nValue < nBase)
				dwColor = 1;
			nValue >>= 8;
			wsprintfA(szNumber, "%ld", nValue);
			fSmall = TRUE;
			break;
		case 8:
			nValue >>= 8;
			wsprintfA(szNumber, "%ld", nValue);
			fSmall = TRUE;
			break;
		case 11:
			if (nValue > nBase)
				dwColor = 3;
			else if (nValue < nBase)
				dwColor = 1;
			nValue >>= 8;
			wsprintfA(szNumber, "%ld", nValue);
			fSmall = TRUE;
			break;
		case 10:
			nValue >>= 8;
			wsprintfA(szNumber, "%ld", nValue);
			fSmall = TRUE;
			break;
		case 37:
		case 39:
		case 41:
		case 43:
		case 45:
			pnPenalty = (int *)DataTblsGetDifficultyLevel(GameGetDifficulty());
			nMaxResist = 0;
			switch (sgatCharStats[i].dwStat)
			{
			case 37:
				nMaxResist = StatsUnitGetValue(ptPlayer, 38, 0);
				break;
			case 39:
				if (StatsUnitTestFireResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestFireResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 40, 0);
				break;
			case 41:
				if (StatsUnitTestLightResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestLightResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 42, 0);
				break;
			case 43:
				if (StatsUnitTestColdResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestColdResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 44, 0);
				break;
			case 45:
				if (StatsUnitTestPoisonResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestPoisonResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 46, 0);
				break;
			}
			if (GameIsExpansion())
				nValue += *pnPenalty;
			else
			{
				switch (GameGetDifficulty())
				{
				case 1:
					nValue -= 20;
					break;
				case 2:
					nValue -= 50;
					break;
				}
			}
			nMaxResist += 75;
			nMaxResist = min(nMaxResist, 95);
			nValue = max(nValue, -100);
			nValue = min(nValue, nMaxResist);
			if (nValue >= nMaxResist && dwColor != 3)
				dwColor = 4;
			else if (nValue < 0)
				dwColor = 1;
			wsprintfA(szNumber, "%ld", nValue);
			break;
		case 31:
			nValue = UnitCalcArmorClassWithBonus(ptPlayer);
			if (StatsUnitTestArmorClassRaised(ptPlayer))
				dwColor = 3;
			if (ptPlayer->ptInventory && INVENTORYFindShieldInHands(ptPlayer->ptInventory, 0) && StatsGetState(ptPlayer, 101))
				dwColor = 3;
			if (StatsUnitTestArmorClassLowered(ptPlayer))
				dwColor = 1;
			wsprintfA(szNumber, "%ld", nValue);
			if (nValue >= 1000 || StrGetUseLanguage() == 6)
				fSmall = TRUE;
			break;
		case 30:
			nLevel = StatsUnitGetBaseValue(ptPlayer, 12, 0);
			nClass = UnitGetClass(ptPlayer);
			if (nLevel != DataTblsGetMaxLevel(nClass))
				nValue = DataTblsGetExperience(nClass, nLevel);
			StrFormatUnsigned(wszNumber, nValue, 128);
			UICharDrawTextCentered(CHAR_X(sgatCharStats[i].nLeft), CHAR_Y(sgatCharStats[i].nY), CHAR_X(sgatCharStats[i].nRight), wszNumber, 0);
			dwColor = 0;
			fDrawn = TRUE;
			break;
		case 13:
			StrFormatUnsigned(wszNumber, nValue, 128);
			UICharDrawTextCentered(CHAR_X(sgatCharStats[i].nLeft), CHAR_Y(sgatCharStats[i].nY), CHAR_X(sgatCharStats[i].nRight), wszNumber, 0);
			dwColor = 0;
			fDrawn = TRUE;
			break;
		default:
			if (nValue > nBase)
				dwColor = 3;
			else if (nValue < nBase)
				dwColor = 1;
			wsprintfA(szNumber, "%ld", nValue);
			break;
		}
		if (fDrawn)
			continue;
		Unicode::win2Unicode(wszNumber, szNumber, 128);
		wszNumber[127].wUnit = 0;
		dwFont = 14;
		if (fSmall)
		{
			if (nValue >= 1000)
				dwFont = D2WinFontSet(0);
			else
			{
				D2WinFontGetTextSize(wszNumber, &nWidth, &nHeight);
				if (nWidth >= sgatCharStats[i].nRight - sgatCharStats[i].nLeft)
					dwFont = D2WinFontSet(0);
			}
		}
		UICharDrawTextCentered(CHAR_X(sgatCharStats[i].nLeft), CHAR_Y(sgatCharStats[i].nY), CHAR_X(sgatCharStats[i].nRight), wszNumber, dwColor);
		dwColor = 0;
		if (dwFont != 14)
			D2WinFontSet(dwFont);
	}
}

static __inline int UICharClassToHit(UNIT *ptPlayer, int nToHit)
{
	CHARSTATSTXT *ptStats;

	if (UnitGetType(ptPlayer) == UNIT_PLAYER)
	{
		ptStats = DataTblsGetCharStats(ptPlayer->dwClassId);
		if (ptStats)
			nToHit += ptStats->ToHitFactor;
	}
	return nToHit;
}

int __fastcall UICharCalcWeaponBlock(UNIT *ptUnit)
{
	STATENTRY atEntries[32];
	INVENTORY *ptInventory;
	UNIT *hRight;
	UNIT *hLeft;
	int nEntries;
	int nBlock;
	int nType;
	int nValue;
	int i;

	if (!ptUnit)
		return 0;
	ptInventory = ptUnit->ptInventory;
	hRight = NULL;
	hLeft = NULL;
	if (ptInventory)
	{
		hRight = INVENTORYGetLocSlot(ptInventory, 4);
		hLeft = INVENTORYGetLocSlot(ptInventory, 5);
	}
	nEntries = StatsUnitGetStatEntries(ptUnit, 348, atEntries, 32);
	nBlock = 0;
	for (i = 0; i < nEntries; i++)
	{
		nType = atEntries[i].wLayer;
		nValue = atEntries[i].nValue;
		if (nType <= 0)
			nBlock = nValue;
		else if (hLeft && ITEMSIsA(hLeft, nType))
		{
			if (nValue > nBlock)
				nBlock = nValue;
		}
		else if (hRight && ITEMSIsA(hRight, nType))
		{
			if (nValue > nBlock)
				nBlock = nValue;
		}
	}
	return nBlock;
}

static int __fastcall UICharCalcChanceToHit(int nToHit)
{
	UNIT *ptPlayer;
	MONSTATS *ptStats;
	MONSTERLEVELSTATS tStats;
	int nDifficultyLevel;
	int nDefence;
	int nChance;
	int nLevel;
	int nClass;

	if (!nToHit)
		return 0;
	ptPlayer = UnitGetPlayer();
	nChance = 100;
	nDifficultyLevel = GameGetDifficulty();
#line 398
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nClass = SelectGetMonsterClass();
	ptStats = DataTblsGetMonStats(nClass);
#line 403
	D2ASSERT(ptStats);
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(nClass, GameIsLadder(), nDifficultyLevel, ptStats->Level[nDifficultyLevel], 2, &tStats);
	nDefence = tStats.nAC;
	if (ptStats->bAlign != 1 && !GameIsExpansion() && GameGetDifficulty())
		nDefence = nDefence * 10 / 12;
	nToHit = UICharClassToHit(ptPlayer, nToHit);
	if (nDefence < 0)
	{
		nToHit -= nDefence;
		nDefence = 0;
	}
	if (nToHit < 0)
	{
		nDefence -= nToHit;
		nToHit = 0;
	}
	if (nToHit || nDefence)
		nChance = nToHit * 100 / (nToHit + nDefence);
	nLevel = StatsUnitGetValue(ptPlayer, 12, 0);
	nChance = nChance * nLevel * 2 / (nLevel + ptStats->Level[nDifficultyLevel]);
	if (nChance < 5)
		return 5;
	if (nChance > 95)
		nChance = 95;
	return nChance;
}

#define CHAR_OVER_CLOSE(nX, nY) \
	((nX) >= gnUiPanelX + 128 && (nX) <= gnUiPanelX + 160 && (nY) >= gnScreenHeight + gnUiPanelY - 92 && (nY) <= gnScreenHeight + gnUiPanelY - 60)
#define CHAR_OVER_SHEET(nX, nY) \
	((nX) >= gnUiPanelX && (nX) <= gnScreenWidth / 2 - 1 && (nY) >= gnUiPanelY && (nY) <= gnScreenHeight + gnUiPanelY - 49)
#define CHAR_OVER_BUTTON(ptButton, nX, nY) \
	((nY) > (ptButton)->nY + gnUiPanelY + gnScreenHeight - 502 && (nY) < (ptButton)->nY + gnUiPanelY + gnScreenHeight - 480 \
	&& (nX) > (ptButton)->nX + gnUiPanelX && (nX) < (ptButton)->nX + gnUiPanelX + 40)

static __inline void UICharOnClickOutside(_PARAMS *ptMsg)
{
	if (D2GfxGetResolution() == 2 && !UIPanelTestPointOnBelt(ptMsg) && LOWORD(ptMsg->dwLParam) <= gnScreenWidth / 2 && (int)(ptMsg->dwLParam >> 16) < gnScreenHeight - 47)
	{
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		ptMsg->dwHandled = 1;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

void __stdcall UICharOnLButtonDown(_PARAMS *ptMsg)
{
	int nX;
	int i;
	int nY;
	UNIT *t60;

	nX = (WORD)ptMsg->dwLParam;
	nY = (ptMsg->dwLParam >> 16);
	if (CHAR_OVER_CLOSE(nX, nY))
	{
		sgdwChar1013bb68 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (!CHAR_OVER_SHEET(nX, nY))
	{
		UICharOnClickOutside(ptMsg);
		return;
	}
	t60 = UnitGetPlayer();
	if (StatsUnitGetBaseValue(t60, 4, 0))
	{
		i = 0; while (i < 4)
		{
			if (CHAR_OVER_BUTTON(&sgatCharStatButtons[i], nX, nY)) {
				sgatCharStatButtons[i].fPressed = 1;
				CursorOnButtonDown(ptMsg);
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SoundInstCreateOrReuse(5, NULL, 0, 0, 0);
				SMsgBreakHandlerChain(ptMsg);
				return; }
			i++;
		} }
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UICharOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX;
	int nY;
	int nPoints;
	int nCount;
	int i;

	nX = (WORD)ptMsg->dwLParam;
	nY = (ptMsg->dwLParam >> 16);
	CursorOnButtonUp(ptMsg);
	sgdwChar1013bb68 = 0;
	if (CHAR_OVER_CLOSE(nX, nY))
	{
		UIChangeState(2, 1, 0);
		return;
	}
	if (!CHAR_OVER_SHEET(nX, nY))
	{
		UICharOnClickOutside(ptMsg);
		return;
	}
	ptPlayer = UnitGetPlayer();
	if (StatsUnitGetBaseValue(ptPlayer, 4, 0))
	{
		for (i = 0; i < 4; i++)
		{
			sgatCharStatButtons[i].fPressed = 0;
			if (CHAR_OVER_BUTTON(&sgatCharStatButtons[i], nX, nY))
			{

				nPoints = StatsUnitGetValue(ptPlayer, 4, 0);
				if (GetKeyState(VK_SHIFT) >= 0)
					nPoints = 1;
				while (nPoints)
				{
					nCount = nPoints;
					if (nCount >= 32)
						nCount = 32;
					nPoints -= nCount;
					MsgSendCommandWord(58, (WORD)((nCount - 1) << 8 | sgatCharStatButtons[i].wStat));
				}
				GameButtonsClear();
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		}
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UICharClearNumberBoxUp(void)
{
	sgdwChar1013bb60 = 0;
}

void __fastcall UICharSetNumberBoxUp(void)
{
	sgdwChar1013bb60 = 1;
}

void __fastcall UICharInit(void)
{
	DWORD nLabel;

	for (nLabel = 0; nLabel < 15; nLabel++)
		sgatCharLabels[nLabel].nLength = Unicode::strlen(StrGetStringByIndex(sgatCharLabels[nLabel].wString));
}

void __fastcall UICharShutdown(void)
{
}
