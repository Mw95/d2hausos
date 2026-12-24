/* The statement logic of UISkillstreeDrawWithPoints, UISkillstreeDrawNoPoints and UISkillstreeDrawSkill follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\skillstree.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../D2Macros.h"
#include "D2Lang.h"

#pragma pack(push, 1)

struct SKILLTREECHART
{
 	HCELFILE	hCel;
 	char		pszFileName[30];
};

#pragma pack(pop)

BOOL __fastcall UISkillstreeTestCursorInBox(int nX, int nY, int nWidth, int nHeight);

static DWORD sgdwSkillstreePage = 1;
static SKILLTREECHART sgptPlayerSkillTreeChart[7] =
{
	{ NULL, "Spells\\skltree_a_back" },
	{ NULL, "Spells\\skltree_s_back" },
	{ NULL, "Spells\\skltree_n_back" },
	{ NULL, "Spells\\skltree_p_back" },
	{ NULL, "Spells\\skltree_b_back" },
	{ NULL, "Spells\\skltree_d_back" },
	{ NULL, "Spells\\skltree_i_back" },
};
static DWORD sgdwSkillstree1010a164 = 1;
static int sganSkillstreeCloseX[7][3] =
{
	{ -149, -220, -305 },
	{ -305, -305, -149 },
	{ -305, -149, -305 },
	{ -305, -220, -305 },
	{ -149, -305, -149 },
	{ -149, -149, -149 },
	{ -220, -149, -305 },
};
static int sganSkillstree10142d08[128] = {0};
static int sganSkillstree10142d80[128] = {0};
static DWORD sgdwSkillstree10142df8 = 0;
static DWORD sgdwSkillstree10142e04 = 0;
static DWORD sgdwSkillstree10142e08 = 0;
static DWORD sgdwSkillstree10142e0c = 0;
static BYTE sgSkillTree108Unused[4] = {0};
static DWORD sgdwSkillstree10142e14 = 0;
static BYTE sgbSkillstree10142e18 = 0;
static DWORD sgdwSkillstree10142e1c = 0;

#define SKILLSTREE_SKILLS	30

#define SKILLSTREE_RIGHT(nX)	(gnScreenWidth - gnUiPanelX - (nX))
#define SKILLSTREE_Y(nY)	(gnScreenHeight + gnUiPanelY + (nY) - 480)
#define SKILLSTREE_ROW_Y(bRow)	((bRow) == 1 ? SKILLSTREE_Y(62) : (bRow) == 2 ? SKILLSTREE_Y(130) : (bRow) == 3 ? SKILLSTREE_Y(198) \
	: (bRow) == 4 ? SKILLSTREE_Y(266) : (bRow) == 5 ? SKILLSTREE_Y(335) : (bRow) == 6 ? SKILLSTREE_Y(403) : 0)
#define SKILLSTREE_COLUMN_X(bColumn)	((bColumn) == 1 ? SKILLSTREE_RIGHT(305) : (bColumn) == 2 ? SKILLSTREE_RIGHT(236) \
	: (bColumn) == 3 ? SKILLSTREE_RIGHT(167) : 0)

static void __fastcall UISkillstreeDrawSkill(int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nState, int nMode);
static void __fastcall UISkillstreeDrawTabHover(DWORD dwPage);

void __fastcall UISkillstreeSetRequestPending(void)
{
	sgdwSkillstree10142e04 = 1;
}

void __fastcall UISkillstreeSetRequestAnswered(void)
{
	sgdwSkillstree10142e04 = 0;
}

void __fastcall UISkillstreeLoadChart(void)
{
#line 136
	D2ASSERT(sgptPlayerSkillTreeChart[gbPlayerType].pszFileName);
	sgptPlayerSkillTreeChart[gbPlayerType].hCel = UILoadCel(sgptPlayerSkillTreeChart[gbPlayerType].pszFileName);
}

void __fastcall UISkillstreeUnloadChart(void)
{
	if (sgptPlayerSkillTreeChart[gbPlayerType].hCel)
	{
		ArchiveFreeCel(sgptPlayerSkillTreeChart[gbPlayerType].hCel);
		sgptPlayerSkillTreeChart[gbPlayerType].hCel = NULL;
	}
}

static __inline int UISkillstreeGetBaseLevel(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	int nLevel;

	nLevel = 0;
	hSkill = SkillsFindByKey(ptUnit, nSkill, -1);
	if (hSkill)
		nLevel = SkillsCalcNodeLevel(ptUnit, hSkill, 0);
	return nLevel;
}

static __inline BOOL UISkillstreeTestBusy(void)
{
	UNIT *ptUnit;

	ptUnit = UnitGetPlayer();
	if (ptUnit && StatsGetState(ptUnit, 54))
		return TRUE;
	return sgdwSkillstree10142e04;
}

void __fastcall UISkillstreeDrawWithPoints(void)
{
	char szPoints[12];
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	UNIT *ptPlayer;
	SKILL *hSkill;
	int nPlayerClass;
	int nSkill;
	int nPoints, nCost;
	int nLevel;
	BOOL fCan;
	int i;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL)
		return;
	nPlayerClass = ptPlayer->dwClassId;
	{
		Unicode wszPoints[10];
		wsprintfA(szPoints, "%i", StatsUnitGetBaseValue(ptPlayer, 5, 0));
		Unicode::toUnicode(wszPoints, szPoints, 9);
		if (UISkillstreeTestBusy())
			D2WinFontDrawText(wszPoints, SKILLSTREE_RIGHT(52), SKILLSTREE_Y(80), 1, 0);
		else
			D2WinFontDrawText(wszPoints, SKILLSTREE_RIGHT(52), SKILLSTREE_Y(80), 0, 0);
	}
	nPoints = StatsUnitGetBaseValue(ptPlayer, 5, 0);
	for (i = 0; i < SkillsGetCountByClass(nPlayerClass); i++)
	{
		nSkill = SkillsGetFirstByClass(nPlayerClass, i);
		ptSkillTxt = DataTblsGetSkills(nSkill);
		if (ptSkillTxt == NULL)
			continue;
		ptDesc = SkillGetDescRow(nSkill);
		if (ptDesc == NULL || sgdwSkillstreePage != ptDesc->skillpage)
			continue;
		if (SkillsTestPrerequisites(ptPlayer, nSkill))
		{
			fCan = TRUE;
			nLevel = 0;
			hSkill = SkillsFindByKey(ptPlayer, nSkill, -1);
			if (hSkill)
				nLevel = SkillsCalcNodeLevel(ptPlayer, hSkill, 0);
			if (nLevel >= SkillGetMaxLevel(ptSkillTxt->skill))
				fCan = FALSE;
			if (!SkillsTestStatRequirements(ptPlayer, nSkill))
				fCan = FALSE;
			nCost = 1;
			if (ptSkillTxt->skpoints != -1)
				nCost = SkillsCalcSkillsFormula(ptPlayer, ptSkillTxt->skpoints, nSkill, nLevel);
			if (nPoints >= nCost && fCan)
			{
				if (sganSkillstree10142d80[i] != 1)
				{
					sganSkillstree10142d80[i] = 0;
					sganSkillstree10142d08[i] = 0;
				}
			}
			else
			{
				sganSkillstree10142d80[i] = -1;
				sganSkillstree10142d08[i] = 5;
			}
			nLevel = 0;
			if (hSkill)
				nLevel = SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
			UISkillstreeDrawSkill(nSkill, ptSkillTxt, nLevel, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
		}
		else
		{
			sganSkillstree10142d80[i] = -1;
			sganSkillstree10142d08[i] = 5;
			hSkill = SkillsFindByKey(ptPlayer, ptSkillTxt->skill, -1);
			if (hSkill && (nLevel = SkillsCalcNodeLevel(ptPlayer, hSkill, 1)) != 0)
				UISkillstreeDrawSkill(nSkill, ptSkillTxt, nLevel, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
			else
				UISkillstreeDrawSkill(nSkill, ptSkillTxt, 0, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
		}
	}
}

static void __fastcall UISkillstreeDrawSkill(int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nState, int nMode)
{

	D2CELCONTEXT tCelContext;
	char szLevel[10];	/* STAND-IN: size guess: 9 and 10 both give 1.07's frame slot order */

	const SKILLDESCTXT *ptDesc;
	HCELFILE hCel;
	int nCursorX, nCursorY;
	DWORD dwFrame;
	int nX, nY;
	UNIT *ptPlayer;
	DWORD dwLevel;
	DWORD dwOther;
	int nBonus;
	DWORD dwColor;
	int i;

	Unicode wszUnused[1024];
	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return;
	nY = SKILLSTREE_ROW_Y(ptDesc->skillrow);
	nX = SKILLSTREE_COLUMN_X(ptDesc->skillcolumn);
	nCursorX = CursorGetX();
	nCursorY = CursorGetY();
	hCel = UISpellselGetClassIconCel(NULL);
	dwFrame = ptDesc->iconcel;
	if (nState == 1)
		dwFrame++;
	if (nCursorX > nX && nCursorX < nX + 48 && nCursorY > nY - 48 && nCursorY < nY)
		nMode = 3;
	if (!(ptSkillTxt->abFlags[SKILLSTXT_FLAG_InGame >> 3] & gdwBitMasks[SKILLSTXT_FLAG_InGame & 7]))
		nMode = 1;
	ptPlayer = UnitGetPlayer();
	dwLevel = SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, nSkill, -1), 0);
	dwOther = SkillsGetBonusByKey(ptPlayer, nSkill);
	if (!dwLevel && dwOther && nState != -1)
		nMode = 3;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = hCel;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, nMode);
	if (nCursorX > nX && nCursorX < nX + 48 && nCursorY > nY - 48 && nCursorY < nY)
	{
		if (nState != -1)
			UISkillDescDrawTreeHint(UnitGetPlayer(), nSkill, nLevel, 0, nX, nY);
		else
			UISkillDescDrawRequiredHint(UnitGetPlayer(), nSkill, nLevel, 0, nX, nY);
	}
	if (dwLevel || nLevel)
	{
		Unicode wszLevel[10];
		wsprintfA(szLevel, "%d", nLevel);
		Unicode::toUnicode(wszLevel, szLevel, 9);
		if (nLevel > 9)
		{
			D2WinFontSet(4);
			nX -= 4;
		}
		else
			D2WinFontSet(1);
		ptPlayer = UnitGetPlayer();
		dwColor = 0;
		nBonus = SkillsGetBonusByKey(ptPlayer, nSkill);
		if (nBonus > 0)
			dwColor = 3;
		else if (nBonus < 0)
			dwColor = 1;
		D2WinFontDrawText(wszLevel, nX + 48, nY + 12, dwColor, 0);
	}
}

void __fastcall UISkillstreeDrawNoPoints(void)
{
	char szPoints[12];
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	UNIT *ptPlayer;
	SKILL *hSkill;
	int nSkill;
	int nLevel;
	int i;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL)
		return;
	if (!sgdwSkillstree10142e0c)
	{
		Unicode wszPoints[10];
		wsprintfA(szPoints, "%d", 0);
		Unicode::toUnicode(wszPoints, szPoints, 9);
		UICharDrawTextCentered(SKILLSTREE_RIGHT(65), SKILLSTREE_Y(80), SKILLSTREE_RIGHT(25), wszPoints, 0);
	}
	for (i = 0; i < SkillsGetCountByClass(UnitGetClass(ptPlayer)); i++)
	{
		nSkill = SkillsGetFirstByClass(UnitGetClass(ptPlayer), i);
		ptSkillTxt = DataTblsGetSkills(nSkill);
		if (ptSkillTxt == NULL)
			continue;
		ptDesc = SkillGetDescRow(nSkill);
		if (ptDesc == NULL || sgdwSkillstreePage != ptDesc->skillpage)
			continue;
		sganSkillstree10142d80[i] = -1;
		sganSkillstree10142d08[i] = 5;
		nLevel = 0;
		hSkill = SkillsFindByKey(ptPlayer, nSkill, -1);
		if (hSkill)
		{
			nLevel = SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
			if (nLevel > 0)
			{
				sganSkillstree10142d80[i] = 0;
				sganSkillstree10142d08[i] = 0;
			}
		}
		UISkillstreeDrawSkill(nSkill, ptSkillTxt, nLevel, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
	}
}

void __fastcall UISkillstreeSetTabColor(void)
{
	sgbSkillstree10142e18 = D2WinPaletteGetColor(0, 0, 0);
}

BOOL __fastcall UISkillstreeUpdateSecondTimer(void)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (dwTick - sgdwSkillstree10142e1c > 1000)
	{
		sgdwSkillstree10142e1c = dwTick;
		return TRUE;
	}
	return FALSE;
}

static __inline void __fastcall UISkillstreeDrawTabText(const Unicode *pwszText, int nY)
{
	int nRight;
	int nLeft;

	nRight = gnViewWidth - gnUiPanelX;
	nLeft = nRight - 90;
	nY += gnScreenHeight + gnUiPanelY - 480;
	UICharDrawTextCentered(nLeft, nY, nRight, pwszText, 0);
}

static void __fastcall UISkillstreeDrawTabTexts(void)
{
	BYTE bClass;

	UISkillstreeDrawTabText(StrGetStringByIndex(4227), 25);
	UISkillstreeDrawTabText(StrGetStringByIndex(4228), 37);
	UISkillstreeDrawTabText(StrGetStringByIndex(4229), 49);
	bClass = gbPlayerType;
	if (bClass == 0)
	{
		UISkillstreeDrawTabText(StrGetStringByIndex(4232), 150);
		UISkillstreeDrawTabText(StrGetStringByIndex(4233), 162);
		UISkillstreeDrawTabText(StrGetStringByIndex(4230), 174);
		UISkillstreeDrawTabText(StrGetStringByIndex(4234), 258);
		UISkillstreeDrawTabText(STRW(4235), 270);
		UISkillstreeDrawTabText(STRW(4230), 282);
		UISkillstreeDrawTabText(STRW(4236), 359);
		UISkillstreeDrawTabText(STRW(4237), 371);
		UISkillstreeDrawTabText(STRW(4230), 383);
	}
	else if (bClass == 3)
	{
		UISkillstreeDrawTabText(STRW(4238), 156);
		UISkillstreeDrawTabText(STRW(4239), 168);
		UISkillstreeDrawTabText(STRW(4240), 264);
		UISkillstreeDrawTabText(STRW(4239), 276);
		UISkillstreeDrawTabText(STRW(4241), 370);
		UISkillstreeDrawTabText(STRW(4230), 382);
	}
	else if (bClass == 2)
	{
		UISkillstreeDrawTabText(STRW(4242), 156);
		UISkillstreeDrawTabText(STRW(4231), 168);
		UISkillstreeDrawTabText(STRW(4243), 258);
		UISkillstreeDrawTabText(STRW(4244), 270);
		UISkillstreeDrawTabText(STRW(4231), 282);
		UISkillstreeDrawTabText(STRW(4245), 376);
	}
	else if (bClass == 4)
	{
		UISkillstreeDrawTabText(STRW(4246), 162);
		UISkillstreeDrawTabText(STRW(4247), 264);
		UISkillstreeDrawTabText(STRW(4248), 276);
		UISkillstreeDrawTabText(STRW(4247), 370);
		UISkillstreeDrawTabText(STRW(4230), 382);
	}
	else if (bClass == 1)
	{
		UISkillstreeDrawTabText(STRW(4249), 156);
		UISkillstreeDrawTabText(STRW(4231), 168);
		UISkillstreeDrawTabText(STRW(4250), 264);
		UISkillstreeDrawTabText(STRW(4231), 276);
		UISkillstreeDrawTabText(STRW(4251), 370);
		UISkillstreeDrawTabText(STRW(4231), 382);
	}
	else if (bClass == 6)
	{
		UISkillstreeDrawTabText(STRW(22516), 150);
		UISkillstreeDrawTabText(STRW(22517), 162);
		UISkillstreeDrawTabText(STRW(22514), 264);
		UISkillstreeDrawTabText(STRW(22515), 276);
		UISkillstreeDrawTabText(STRW(22513), 370);
	}
	else if (bClass == 5)
	{
		UISkillstreeDrawTabText(STRW(22512), 162);
		UISkillstreeDrawTabText(STRW(22510), 264);
		UISkillstreeDrawTabText(STRW(22511), 276);
		UISkillstreeDrawTabText(STRW(22509), 370);
	}
}

static __inline BOOL __fastcall UISkillstreeIsCursorInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = CursorGetX();
	nCursorY = CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

void __fastcall UISkillstreeDrawPanel(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	DWORD dwFrame;
	int nX;
	int i;

	ptPlayer = UnitGetPlayer();
	D2WinFontSet(1);
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	dwFrame = sgdwSkillstreePage;
	sgdwSkillstree10142e14 = 1;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	tCelContext.hCelFile = sgptPlayerSkillTreeChart[gbPlayerType].hCel;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(320), SKILLSTREE_Y(256), -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(64), SKILLSTREE_Y(256), -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(320), SKILLSTREE_Y(432), -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(64), SKILLSTREE_Y(432), -1, 5, 0);
	dwFrame <<= 2;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(320), SKILLSTREE_Y(256), -1, 5, 0);
	tCelContext.dwFrame = dwFrame + 1;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(64), SKILLSTREE_Y(256), -1, 5, 0);
	tCelContext.dwFrame = dwFrame + 2;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(320), SKILLSTREE_Y(432), -1, 5, 0);
	tCelContext.dwFrame = dwFrame + 3;
	D2GfxScaleDrawCel(&tCelContext, SKILLSTREE_RIGHT(64), SKILLSTREE_Y(432), -1, 5, 0);
	UISkillstreeDrawTabTexts();
	if (StatsUnitGetBaseValue(ptPlayer, 5, 0) > 0)
	{
		sgdwSkillstree10142e08 = 1;
		sgdwSkillstree10142e0c = 1;
		UISkillstreeDrawWithPoints();
	}
	else
	{
		sgdwSkillstree10142e08 = 0;
		sgdwSkillstree10142e0c = 0;
		UISkillstreeDrawNoPoints();
	}
	nX = sganSkillstreeCloseX[gbPlayerType][sgdwSkillstreePage - 1];
	if (nX == -149)
		sgdwSkillstree1010a164 = 1;
	else if (nX == -220)
		sgdwSkillstree1010a164 = 2;
	else if (nX == -305)
		sgdwSkillstree1010a164 = 3;
	nX += gnScreenWidth - gnUiPanelX;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (sgdwSkillstree10142df8 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, nX, SKILLSTREE_Y(417), -1, 5, 0);
	if (sgdwSkillstree1010a164 == 1)
	{
		if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(149), SKILLSTREE_Y(417), 34, 34))
			D2WinFontSetHoverText(StrGetStringByIndex(4144), SKILLSTREE_RIGHT(134), SKILLSTREE_Y(382), 0, 1);
	}
	else if (sgdwSkillstree1010a164 == 2)
	{
		if (UISkillstreeTestCursorInBox(SKILLSTREE_RIGHT(220), SKILLSTREE_Y(417), 34, 34))
			D2WinFontSetHoverText(StrGetStringByIndex(4144), SKILLSTREE_RIGHT(205), SKILLSTREE_Y(382), 0, 1);
	}
	else if (sgdwSkillstree1010a164 == 3)
	{
		if (UISkillstreeTestCursorInBox(SKILLSTREE_RIGHT(305), SKILLSTREE_Y(417), 34, 34))
			D2WinFontSetHoverText(StrGetStringByIndex(4144), SKILLSTREE_RIGHT(290), SKILLSTREE_Y(382), 0, 1);
	}
	UISkillstreeDrawTabHover(sgdwSkillstreePage);
}

static void __fastcall UISkillstreeDrawTabHover(DWORD dwPage)
{

	int nCursorX, nCursorY;
	int nTabY;
	BOOL fOver;
	BOOL fLower, fMiddle, fUpper;

	nCursorX = CursorGetX();
	nCursorY = CursorGetY();
	Unicode wszUnused[50];
	nTabY = 0;
	fOver = FALSE;
	fLower = FALSE;
	fMiddle = FALSE;
	fUpper = FALSE;
	sgbSkillstree10142e18 = D2WinPaletteGetColor(0, 0, 0);
	if (nCursorX >= SKILLSTREE_RIGHT(89) && nCursorX <= SKILLSTREE_RIGHT(-1))
	{
		if (dwPage == 1)
		{
			if (nCursorY <= SKILLSTREE_Y(324) && nCursorY >= SKILLSTREE_Y(216))
				fMiddle = TRUE;
			else if (nCursorY <= SKILLSTREE_Y(216) && nCursorY >= SKILLSTREE_Y(108))
				fUpper = TRUE;
		}
		else if (dwPage == 2)
		{
			if (nCursorY <= SKILLSTREE_Y(216) && nCursorY >= SKILLSTREE_Y(108))
				fUpper = TRUE;
			else if (nCursorY <= SKILLSTREE_Y(432) && nCursorY >= SKILLSTREE_Y(324))
				fLower = TRUE;
		}
		else if (dwPage == 3)
		{
			if (nCursorY <= SKILLSTREE_Y(324) && nCursorY >= SKILLSTREE_Y(216))
				fMiddle = TRUE;
			else if (nCursorY <= SKILLSTREE_Y(432) && nCursorY >= SKILLSTREE_Y(324))
				fLower = TRUE;
		}
		if (fLower)
		{
			nTabY = SKILLSTREE_Y(324);
			fOver = TRUE;
		}
		else if (fMiddle)
		{
			nTabY = SKILLSTREE_Y(216);
			fOver = TRUE;
		}
		else if (fUpper)
		{
			nTabY = SKILLSTREE_Y(108);
			fOver = TRUE;
		}
	}
	D2WinFontSet(1);
	if (fOver)
	{
		GfxDrawRect(SKILLSTREE_RIGHT(89), nTabY + 5, 90, 20, sgbSkillstree10142e18, 6);
		if (fLower)
			UICharDrawTextCentered(SKILLSTREE_RIGHT(89), nTabY + 20, 90, StrGetStringByIndex(4226), 0);
		if (fMiddle)
			UICharDrawTextCentered(SKILLSTREE_RIGHT(89), nTabY + 20, 90, StrGetStringByIndex(4225), 0);
		if (fUpper)
			UICharDrawTextCentered(SKILLSTREE_RIGHT(89), nTabY + 20, 90, StrGetStringByIndex(4224), 0);
	}
}

BOOL __fastcall UISkillstreeTestCursorInBox(int nX, int nY, int nWidth, int nHeight)	/* STAND-IN: ICF twin: 1.08 0x6fb4b0a0, behind the tab hover; name invented */
{
	int nCursorX, nCursorY;

	nCursorX = CursorGetX();
	nCursorY = CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

void __stdcall UISkillstreeOnMouseDown(_PARAMS *ptMsg)
{
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	UNIT *ptPlayer;
	int nPlayerClass;
	int nSkill;
	int nX, nY;
	int nRowY, nColumnX;
	DWORD dwPage;
	int i;

	nX = LOWORD(ptMsg->dwLParam);
	nY = (ptMsg->dwLParam >> 16);
	if (UIPanelTestPointOnBelt(ptMsg))
		return;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL)
		return;
	nPlayerClass = ptPlayer->dwClassId;
	if (nY > gnScreenHeight - 48)
		return;
	if (!sgdwSkillstree10142e14)
	{
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > SKILLSTREE_RIGHT(320) && nX < SKILLSTREE_RIGHT(88) && StatsUnitGetBaseValue(ptPlayer, 5, 0) <= 0)
	{
		for (i = 0; i < SkillsGetCountByClass(nPlayerClass); i++)
		{
			nSkill = SkillsGetFirstByClass(nPlayerClass, i);
			ptSkillTxt = DataTblsGetSkills(nSkill);
			if (ptSkillTxt == NULL)
				continue;
			ptDesc = SkillGetDescRow(nSkill);
			if (ptDesc == NULL)
				continue;
			if (sgdwSkillstreePage == ptDesc->skillpage)
			{
				nRowY = SKILLSTREE_ROW_Y(ptDesc->skillrow);
				if (nY > nRowY - 48 && nY < nRowY)
				{
					nColumnX = SKILLSTREE_COLUMN_X(ptDesc->skillcolumn);
					if (nX > nColumnX && nX < nColumnX + 48 && sganSkillstree10142d80[i] == 0 && !(ptSkillTxt->abFlags[SKILLSTXT_FLAG_passive >> 3] & gdwBitMasks[SKILLSTXT_FLAG_passive & 7]))
					{
						MsgSendCommandTwoDwords(60, ptSkillTxt->skill, -1);
						UIChangeState(4, 1, 0);
						continue;
					}
				}
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	if (nX >= SKILLSTREE_RIGHT(88))
	{
		if (nX <= SKILLSTREE_RIGHT(0))
		{
			dwPage = sgdwSkillstreePage;
			if (nY > SKILLSTREE_Y(108) && nY < SKILLSTREE_Y(215))
				sgdwSkillstreePage = 3;
			if (nY > SKILLSTREE_Y(216) && nY < SKILLSTREE_Y(323))
				sgdwSkillstreePage = 2;
			if (nY > SKILLSTREE_Y(324) && nY < gnScreenHeight - 49)
				sgdwSkillstreePage = 1;
			if (sgdwSkillstreePage != dwPage)
				SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	if (sgdwSkillstree1010a164 == 1)
	{
		if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(149), SKILLSTREE_Y(417), 34, 34))
		{
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwSkillstree10142df8 = 1;
		}
	}
	else if (sgdwSkillstree1010a164 == 2)
	{
		if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(220), SKILLSTREE_Y(417), 34, 34))
		{
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwSkillstree10142df8 = 1;
		}
	}
	else if (sgdwSkillstree1010a164 == 3)
	{
		if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(305), SKILLSTREE_Y(417), 34, 34))
		{
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwSkillstree10142df8 = 1;
		}
	}
	if (nX <= SKILLSTREE_RIGHT(320) || nX >= SKILLSTREE_RIGHT(88))
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (StatsUnitGetBaseValue(ptPlayer, 5, 0) > 0)
	{
		for (i = 0; i < SkillsGetCountByClass(nPlayerClass); i++)
		{
			nSkill = SkillsGetFirstByClass(nPlayerClass, i);
			ptSkillTxt = DataTblsGetSkills(nSkill);
			if (ptSkillTxt == NULL)
				continue;
			ptDesc = SkillGetDescRow(nSkill);
			if (ptDesc == NULL)
				continue;
			if (sgdwSkillstreePage == ptDesc->skillpage)
			{
				nRowY = SKILLSTREE_ROW_Y(ptDesc->skillrow);
				if (nY > nRowY - 48 && nY < nRowY)
				{
					nColumnX = SKILLSTREE_COLUMN_X(ptDesc->skillcolumn);
					if (nX > nColumnX && nX < nColumnX + 48 && sganSkillstree10142d80[i] == 0)
					{
						sganSkillstree10142d80[i] = 1;
						sganSkillstree10142d08[i] = 3;
						CursorOnButtonDown(ptMsg);
						ptMsg->dwHandled = 1;
						ptMsg->dwResult = 0;
						SoundInstCreateOrReuse(5, NULL, 0, 0, 0);
						SMsgBreakHandlerChain(ptMsg);
						return;
					}
				}
			}
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UISkillstreeOnMouseUp(_PARAMS *ptMsg)
{
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	UNIT *ptPlayer;
	int nPlayerClass;
	int nPoints;
	int nX, nY;
	int nRowY, nColumnX;
	DWORD dwPlace;
	int i;
	int nSkill;
	int nTop;
	int nRight;

	nX = LOWORD(ptMsg->dwLParam);
	nY = (ptMsg->dwLParam >> 16);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL)
		return;
	nPlayerClass = ptPlayer->dwClassId;
	CursorOnButtonUp(ptMsg);
	if (UIPanelTestPointOnBelt(ptMsg))
		return;
	if (!sgdwSkillstree10142e14)
	{
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (sgdwSkillstree10142df8)
	{
		dwPlace = sgdwSkillstree1010a164;
		sgdwSkillstree10142df8 = 0;
		if (dwPlace == 1)
		{
			if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(149), SKILLSTREE_Y(417), 34, 34))
				UIChangeState(4, 2, 0);
		}
		else if (dwPlace == 2)
		{
			if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(220), SKILLSTREE_Y(417), 34, 34))
				UIChangeState(4, 2, 0);
		}
		else if (dwPlace == 3)
		{
			if (UISkillstreeIsCursorInBox(SKILLSTREE_RIGHT(305), SKILLSTREE_Y(417), 34, 34))
				UIChangeState(4, 2, 0);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnScreenWidth / 2)
	{
		nPoints = StatsUnitGetBaseValue(ptPlayer, 5, 0);
		if (nPoints > 0)
		{
			for (i = 0; i < SkillsGetCountByClass(nPlayerClass); i++)
			{
				nSkill = SkillsGetFirstByClass(nPlayerClass, i);
				ptSkillTxt = DataTblsGetSkills(nSkill);
				if (ptSkillTxt == NULL)
					continue;
				ptDesc = SkillGetDescRow(nSkill);
				if (ptDesc == NULL)
					continue;
				if (sgdwSkillstreePage == ptDesc->skillpage)
				{
					nRowY = SKILLSTREE_ROW_Y(ptDesc->skillrow);
					nTop = nRowY - 48;
					if (nY > nTop && nY < nRowY)
					{
						nColumnX = SKILLSTREE_COLUMN_X(ptDesc->skillcolumn);
						nRight = nColumnX + 48;
						if (nX > nColumnX && nX < nRight && sganSkillstree10142d80[i] == 1)
						{
							if ((ptSkillTxt->skpoints == -1 || SkillsCalcSkillsFormula(ptPlayer, ptSkillTxt->skpoints, nSkill, UISkillstreeGetBaseLevel(ptPlayer, nSkill)) <= nPoints)
								&& UISkillstreeGetBaseLevel(ptPlayer, nSkill) <= SkillGetMaxLevel(ptSkillTxt->skill) && !UISkillstreeTestBusy())
							{
								MsgSendCommandWord(59, (WORD)nSkill);
								sgdwSkillstree10142e04 = 0;
							}
							sganSkillstree10142d80[i] = 0;
							sganSkillstree10142d08[i] = 0;
							ptMsg->dwHandled = 1;
							ptMsg->dwResult = 0;
							SMsgBreakHandlerChain(ptMsg);
							return;
						}
					}
				}
				if (sganSkillstree10142d80[i] != -1)
				{
					sganSkillstree10142d80[i] = 0;
					sganSkillstree10142d08[i] = 0;
				}
			}
		}
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

void __fastcall UISkillstreeReleaseButtons(void)
{
	UNIT *ptPlayer;
	int i;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL)
		return;
	for (i = 0; i < SkillsGetCountByClass(UnitGetClass(ptPlayer)); i++)
	{
		if (sganSkillstree10142d80[i] == 1)
			sganSkillstree10142d80[i] = 0;
	}
}
