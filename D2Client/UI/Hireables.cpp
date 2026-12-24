/* The statement logic of PartyDrawLifeBar, PartyTestOnHirelingIcon, PartyLoadIcons, PartyFreeIcons, PartyGetPetIcon, PartyDrawLabel, PartyDrawUnitName, PartyDrawPetLabel, PartyDrawCount, PartyDrawHireling, PartyDrawPet, PartyDrawPetCount, PartyDrawSinglePet, PartyDrawMembers and PartyDrawIcons follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Ui\\Hireables.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"

#define NUM_CLASSICONS		5
#define NUM_CLASSICONS_EXP	7
#define NUM_PETICONS_ROW	5
static HCELFILE *sgphPetIcons = NULL;
static HCELFILE sgahClassIcons[NUM_CLASSICONS_EXP] = {0};
static int sgnPetIconMode = 0;
static BYTE sgabPetColors[3] = {0};
static BYTE sgbPetColorsSet = 0;
static int sgnPartyHirelingX = 0;
static int sgnPartyHirelingY = 0;
static BOOL sgfPartyHirelingDropOk = 0;
static BOOL sgfPartyHirelingHover = 0;
static BYTE sgbPartyPopupHireling = 0;
static DWORD sgdwPartyHirelingHoverTick = 0;

BOOL __fastcall PartyTestHirelingItem(BOOL fSound);

static __inline UNIT *PartyGetCursorItem(void)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		return INVENTORYGetCursorItem(ptPlayer->ptInventory);
	return NULL;
}

BOOL __fastcall PartyTestIconsShown(void)
{
	return sgnPetIconMode != 2;
}

void __fastcall PartyLoadIcons(void)
{
	char aszIcons[NUM_CLASSICONS][32] = {
		"Hireables\\AmazonIcon", "Hireables\\SorceressIcon", "Hireables\\BarbarianIcon",
		"Hireables\\PaladinIcon", "Hireables\\NecromancerIcon"};
	char aszExpIcons[NUM_CLASSICONS_EXP][32] = {
		"Hireables\\AssassinIcon", "Hireables\\DruidIcon"};
	int nIcon;
	int nSize;
	int i;

	memset(sgahClassIcons, 0, sizeof(sgahClassIcons));
	nIcon = 0;
	for (i = 0; i < NUM_CLASSICONS; i++, nIcon++)
		sgahClassIcons[nIcon] = UILoadCel(aszIcons[i]);
	if (FogIsExpansion())
	{
		for (i = 0; i < NUM_CLASSICONS_EXP; i++, nIcon++)
		{
			if (!strlen(aszExpIcons[i]))
				break;
			sgahClassIcons[nIcon] = UILoadCel(aszExpIcons[i]);
		}
	}
	nSize = sgptDataTables->nNumPetTypes * NUM_PETICONS_ROW * sizeof(HCELFILE);
#line 150
	sgphPetIcons = (HCELFILE *)ErrorManagerPoolAlloc(NULL, nSize, D2_THIS_FILE, __LINE__, 0);
	memset(sgphPetIcons, 0, nSize);
}

void __fastcall PartyFreeIcons(void)
{
	int nIcons;
	int i;

	for (i = 0; i < NUM_CLASSICONS_EXP; i++)
	{
		if (sgahClassIcons[i])
		{
			ArchiveFreeCel(sgahClassIcons[i]);
			sgahClassIcons[i] = NULL;
		}
	}
	if (sgphPetIcons == NULL)
		return;
	nIcons = sgptDataTables->nNumPetTypes * NUM_PETICONS_ROW;
	for (i = 0; i < nIcons; i++)
	{
		if (sgphPetIcons[i])
			ArchiveFreeCel(sgphPetIcons[i]);
	}
#line 183
	ErrorManagerPoolFree(NULL, sgphPetIcons, D2_THIS_FILE, __LINE__, 0);
	sgphPetIcons = NULL;
}

void __fastcall PartyInitColors(BOOL fForce)
{
	if (!fForce)
	{
		if (sgbPetColorsSet)
			return;
		sgbPetColorsSet = 1;
	}
	sgabPetColors[0] = D2WinPaletteGetColor(0, 128, 0);
	sgabPetColors[1] = D2WinPaletteGetColor(192, 192, 0);
	sgabPetColors[2] = D2WinPaletteGetColor(255, 0, 0);
}

void __fastcall PartyResetColors(void)
{
	sgbPetColorsSet = 0;
}

HCELFILE __fastcall PartyGetPetIcon(UNIT *ptPlayer, int nPetType, DWORD *pdwPet, DWORD *pdwDrawLife)
{
	PTPETTYPETXT ptPetType;
	DWORD dwPet;
	int nClass;
	int nIcon;
	int nSlot;
	int i;

	ptPetType = DataTblsGetPetType(nPetType);
	if (ptPetType == NULL)
		return NULL;
	if (pdwDrawLife != NULL)
		*pdwDrawLife = ptPetType->abFlags[PETTYPETXT_FLAG_drawhp >> 3] & gdwBitMasks[PETTYPETXT_FLAG_drawhp & 7];
	dwPet = RosterPetsFindFirstOfKind(ptPlayer, nPetType, FALSE);
	*pdwPet = dwPet;
	if (dwPet == -1)
		return NULL;
	nClass = RosterPetsGetClass(dwPet);
	nIcon = 0;
	for (i = 1; i < NUM_PETICONS_ROW; i++)
	{
		if (nClass == ptPetType->mclass[i - 1] && ptPetType->micon[i - 1][0])
		{
			nIcon = i;
			break;
		}
	}
	nSlot = nPetType * NUM_PETICONS_ROW + nIcon;
	if (sgphPetIcons[nSlot] == NULL)
	{
		char szPath[256];

		sprintf(szPath, "hireables\\%s", ptPetType->baseicon + nIcon * 32);
		sgphPetIcons[nSlot] = UILoadCel(szPath);
	}
	return sgphPetIcons[nSlot];
}

static __inline int PartyMin(int nA, int nB)
{
	if (nA < nB)
		return nA;
	return nB;
}

static __inline int PartyMax(int nA, int nB)
{
	if (nA > nB)
		return nA;
	return nB;
}

static void __fastcall PartyDrawLifeBar(DWORD dwId, int nX, DWORD dwPetType)
{
	int nLife;
	int nRight;
	int nEnd;
	BYTE bColor;

	nLife = dwPetType ? RosterPetsGetLife(dwId) : RosterGetLife(dwId);
	if (!nLife)
		return;
	nEnd = nX + 46;
	nLife = PartyMin(PartyMax(nLife, 0), 100);
	nRight = nLife * 46 / 100 + nX;
	PartyInitColors(FALSE);
	bColor = sgabPetColors[0];
	if (nLife < 50)
		bColor = sgabPetColors[1];
	if (nLife < 25)
		bColor = sgabPetColors[2];
	D2GfxScaleFillSpan(nX, 14, nRight, 19, bColor, 5);
	D2GfxScaleFillSpan(nRight, 14, nEnd, 19, 0, 5);
}

static __inline void PartyDrawLabel(Unicode *pwszText, int nX, int nY, DWORD dwArg)
{
	DWORD dwFont;
	Unicode *pwszEnd;

	dwFont = D2WinFontSet(6);
	pwszEnd = &pwszText[31];
	while (D2WinFontGetTextWidth(pwszText) > 66)
		(--pwszEnd)->wUnit = 0;
	nX += 22 - D2WinFontGetTextWidth(pwszText) / 2;
	if (nX < 0)
		nX = 0;
	D2WinFontDrawText(pwszText, nX, nY, dwArg, 0);
	D2WinFontSet(dwFont);
}

static void __fastcall PartyDrawUnitName(UNIT *ptUnit, int nX, int nY)
{
	if (ptUnit)
	{
		Unicode wszText[32];

		memset(wszText, 0, sizeof(wszText));
		Unicode::strncpy(wszText, UnitGetName(ptUnit), 32);
		wszText[31] = 0;
		PartyDrawLabel(wszText, nX, nY, 0);
	}
}

static void __fastcall PartyDrawPetLabel(int nPetType, int nX, int nY)
{
	PTPETTYPETXT ptPetType;

	ptPetType = DataTblsGetPetType(nPetType);
	if (ptPetType != NULL && ptPetType->name > 0 && ptPetType->name != 5382)
	{
		Unicode wszText[32];

		Unicode::strcpy(wszText, StrGetStringByIndex(ptPetType->name));
		PartyDrawLabel(wszText, nX, nY, 0);
	}
}

static void __fastcall PartyDrawCount(int nCount, int nX)
{
	Unicode wszNumber[32];
	Unicode wszText[32];
	char szNumber[32];
	Unicode *pwszEnd;
	DWORD dwFont;

	sprintf(szNumber, "%d", nCount);
	memset(wszText, 0, sizeof(wszText));
	Unicode::toUnicode(wszNumber, szNumber, 32);
	Unicode::strncpy(wszText, wszNumber, 32);
	wszText[31] = 0;
	pwszEnd = &wszText[Unicode::strlen(wszText)];
	while (D2WinFontGetTextWidth(wszText) > 46)
		(--pwszEnd)->wUnit = 0;
	dwFont = D2WinFontSet(6);
	D2WinFontDrawText(wszText, nX + 8, 55, 0, 0);
	D2WinFontSet(dwFont);
}

static __inline void PartyDrawRosterName(const char *pszName, int nX, int nY)
{
	Unicode wszText[32];

	Unicode::toUnicode(wszText, pszName, 32);
	PartyDrawLabel(wszText, nX, nY, 0);
}

static __inline void __fastcall PartyStepY(int *pnY, int *pnStep)
{
	if (*pnStep)
	{
		*pnY -= *pnStep;
		*pnStep = 0;
	}
	else
	{
		*pnStep = 10;
		*pnY += 10;
	}
}

static __inline BOOL PartyDrawMembers(UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep)
{
	ROSTERINFO *ptRoster;
	HCELFILE hCel;
	DWORD dwId;
	BOOL fDrawn;
	WORD wParty;
	DWORD dwPlayerId;

	fDrawn = FALSE;
	wParty = FriendlyGetUnitParty(ptPlayer);
	dwPlayerId = UnitGetId(ptPlayer);
	if (wParty != 65535 && !sgnPetIconMode)
	{
		for (ptRoster = RosterGetNext(NULL); ptRoster; ptRoster = RosterGetNext(ptRoster))
		{
			if (wParty != RosterGetSharedParty(ptRoster))
				continue;
			dwId = RosterGetUnitId(ptRoster);
			if (dwId == dwPlayerId)
				continue;
			switch (RosterGetClass(ptRoster))
			{
			case 0:
				hCel = sgahClassIcons[0];
				break;
			case 1:
				hCel = sgahClassIcons[1];
				break;
			case 4:
				hCel = sgahClassIcons[2];
				break;
			case 3:
				hCel = sgahClassIcons[3];
				break;
			case 2:
				hCel = sgahClassIcons[4];
				break;
			case 6:
				hCel = sgahClassIcons[5];
				break;
			case 5:
				hCel = sgahClassIcons[6];
				break;
			default:
				continue;
			}
			if (!hCel)
				continue;
			PartyDrawLifeBar(dwId, *pnX, 0);
			PartyDrawRosterName(RosterGetName(ptRoster), *pnX, *pnY);
			PartyStepY(pnY, pnStep);
			D2CELCONTEXT tCelContext;
			memset(&tCelContext, 0, sizeof(tCelContext));
			tCelContext.hCelFile = hCel;
			D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
			fDrawn = TRUE;
			*pnX += 56;
		}
	}
	if (fDrawn)
		return TRUE;
	return FALSE;
}

static __inline BOOL PartyDrawHireling(UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = PartyGetPetIcon(ptPlayer, 7, &dwPet, NULL);
	if (tCelContext.hCelFile == NULL)
		return FALSE;
	PartyDrawLifeBar(dwPet, *pnX, 7);
	PartyDrawUnitName(UnitGetFromId(dwPet, UNIT_MONSTER), *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	sgnPartyHirelingX = *pnX;
	sgnPartyHirelingY = *pnY;
	if (sgfPartyHirelingHover && sgdwPartyHirelingHoverTick && GetTickCount() - sgdwPartyHirelingHoverTick >= 700)
		sgfPartyHirelingDropOk = TRUE;
	if (sgfPartyHirelingDropOk)
		D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 7, 0);
	else
		D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

static BOOL __fastcall PartyDrawPet(UNIT *ptPlayer, int nPetType, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = PartyGetPetIcon(ptPlayer, nPetType, &dwPet, NULL);
	if (tCelContext.hCelFile == NULL)
		return FALSE;
	PartyDrawLifeBar(dwPet, *pnX, nPetType);
	PartyDrawPetLabel(nPetType, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

static BOOL __fastcall PartyDrawPetCount(UNIT *ptPlayer, int nPetType, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;
	DWORD dwDrawLife;
	int nCount;

	nCount = RosterPetsCalcKindCount(ptPlayer, nPetType);
	if (!nCount)
		return FALSE;
	memset(&tCelContext, 0, sizeof(tCelContext));
	dwDrawLife = 0;
	tCelContext.hCelFile = PartyGetPetIcon(ptPlayer, nPetType, &dwPet, &dwDrawLife);
	if (tCelContext.hCelFile == NULL)
		return FALSE;
	if (nCount == 1 && dwDrawLife)
	{
		dwPet = RosterPetsFindFirstOfKind(ptPlayer, nPetType, FALSE);
		PartyDrawLifeBar(dwPet, *pnX, nPetType);
	}
	PartyDrawCount(nCount, *pnX);
	PartyDrawPetLabel(nPetType, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

static BOOL __fastcall PartyDrawSinglePet(UNIT *ptPlayer, int nPetType, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = PartyGetPetIcon(ptPlayer, nPetType, &dwPet, NULL);
	if (tCelContext.hCelFile == NULL)
		return FALSE;
	PartyDrawLifeBar(dwPet, *pnX, nPetType);
	PartyDrawPetLabel(nPetType, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

void __fastcall PartyDrawIcons(void)
{
	PTPETTYPETXT ptPetType;
	UNIT *ptPlayer;
	int nY;
	int nStep;
	int nX;
	int nSplit;
	BOOL fDrawn;
	int i;

	ptPlayer = UnitGetPlayer();
	nY = 72;
	nStep = 0;
	nX = 15;
	nSplit = ScrollGetSplit();
	if (nSplit == 3 || nSplit == 2 || UIGetState(9) || UIGetState(11) || sgnPetIconMode == 2)
	{
		sgfPartyHirelingDropOk = FALSE;
		sgfPartyHirelingHover = FALSE;
		return;
	}
	if (GameIsExpansion() && !UIGetState(35) && sgnPetIconMode != 2 && RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE) != -1)
		UIChangeState(35, 0, 0);
	fDrawn = FALSE;
	fDrawn |= PartyDrawMembers(ptPlayer, &nX, &nY, &nStep);
	fDrawn |= PartyDrawHireling(ptPlayer, &nX, &nY, &nStep);
	for (i = 0; i < sgptDataTables->nNumPetTypes; i++)
	{
		ptPetType = DataTblsGetPetType(i);
		if (ptPetType == NULL)
			continue;
		switch (ptPetType->icontype)
		{
		case 1:
			fDrawn |= PartyDrawPet(ptPlayer, i, &nX, &nY, &nStep);
			break;
		case 2:
			fDrawn |= PartyDrawPetCount(ptPlayer, i, &nX, &nY, &nStep);
			break;
		case 3:
			fDrawn |= PartyDrawSinglePet(ptPlayer, i, &nX, &nY, &nStep);
			break;
		}
	}
	if (!fDrawn)
		UIChangeState(19, 1, 0);
	if (sgbPartyPopupHireling && !UIGetState(36) && UIChangeState(36, 0, 0))
	{
		SRegSaveValue("Diablo II", "PopupHireling", 0, 1);
		sgbPartyPopupHireling = 0;
	}
	if (sgfPartyHirelingHover && sgfPartyHirelingDropOk)
	{
		const Unicode *pwszClick;
		const Unicode *pwszFormat;
		const Unicode *pwszSpace;
		Unicode wszText[256];

		wszText[0] = 0;
		pwszClick = StrGetStringByIndex(22690);
		pwszFormat = StrGetStringByIndex(22691);
		pwszSpace = StrGetStringByIndex(3998);
		Unicode::sprintf(256, wszText, pwszFormat, UICmdTblFormatKeyShortName(54, 1));
		UITextAppend(wszText, pwszSpace);
		UITextAppend(wszText, pwszClick);
		D2WinFontSetHoverText(wszText, sgnPartyHirelingX, sgnPartyHirelingY + 36, 0, 0);
	}
}

void __fastcall PartyUpdatePanel(void)
{
	UNIT *ptPlayer;
	BOOL fPet;
	BOOL fShow;
	DWORD dwPet;
	UNIT *hPet;

	if (sgnPetIconMode == 2)
	{
		sgdwPartyHirelingHoverTick = 0;
		sgfPartyHirelingHover = FALSE;
		sgfPartyHirelingDropOk = FALSE;
		return;
	}
	ptPlayer = UnitGetPlayer();
	fPet = FALSE;
	if (RosterPetsTestHasPet(ptPlayer))
		fPet = TRUE;
	fShow = RosterTestPartyMate(ptPlayer) && sgnPetIconMode != 1 || fPet;
	if (fShow)
	{
		dwPet = RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE);
		if (dwPet == -1 || (hPet = UnitGetFromId(dwPet, UNIT_MONSTER)) != NULL && UnitIsDead(hPet))
		{
			sgdwPartyHirelingHoverTick = 0;
			sgfPartyHirelingHover = FALSE;
			sgfPartyHirelingDropOk = FALSE;
		}
		if (!UIGetState(19))
			UIChangeState(19, 0, 0);
	}
	else
	{
		sgdwPartyHirelingHoverTick = 0;
		sgfPartyHirelingHover = FALSE;
		sgfPartyHirelingDropOk = FALSE;
		if (UIGetState(19))
			UIChangeState(19, 1, 0);
	}
}

void __stdcall PartyOnKeySelectUnit(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *ptUnit;

	if (sgnPetIconMode == 2)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	ptPlayer = UnitGetPlayer();
	if (RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE) != -1)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	ptUnit = UnitGetFromId(-1, 1);
	if (!ptUnit)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	SelectSetPetInfoValue(ptPlayer, ptUnit, 1);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

BOOL __fastcall PartyTestOnHirelingIcon(_PARAMS *ptMsg)	/* FIT: the word (external): static in 1.09d's text, 1.14d's bytes fit both */
{
	int nX, nY;

	nX = (WORD)ptMsg->dwLParam;
	nY = ptMsg->dwLParam >> 16;
	return sgnPetIconMode != 2 && nX >= sgnPartyHirelingX && nX <= sgnPartyHirelingX + 46 && nY >= 24 && nY <= 60;
}

void __stdcall PartyOnHirelingButtonUp(_PARAMS *ptMsg)
{
	if (!GameIsExpansion())
		return;
	ptMsg->dwHandled = 0;
	if (!PartyTestOnHirelingIcon(ptMsg))
	{
		sgdwPartyHirelingHoverTick = 0;
		return;
	}
	if (!PartyTestHirelingItem(TRUE))
		return;
	MsgSendCommandWord(97, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

BOOL __fastcall PartyTestHirelingItem(BOOL fSound)
{
	UNIT *ptPlayer;
	UNIT *hItem;
	UNIT *ptHireling;
	DWORD dwId;
	BOOL fOk;

	if (!GameIsExpansion())
		return FALSE;
	fOk = FALSE;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return FALSE;
	hItem = PartyGetCursorItem();
	if (!hItem)
		return FALSE;
	dwId = RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE);
	if (dwId == -1)
		return FALSE;
#line 955
	if (!ITEMSDataTestFlags(hItem, 16) || ITEMSDataTestFlags(hItem, 256))
	{
		if (fSound)
			UnitSndPlayEventById(dwId, 1, 86);
		return FALSE;
	}
	if (ITEMSIsA(hItem, 76) || ITEMSIsA(hItem, 80) || ITEMSIsA(hItem, 81))
	{
		if (fSound)
			UnitSndPlayEventById(dwId, 1, 84);
		return TRUE;
	}
	if (ITEMSIsA(hItem, 3) || ITEMSIsA(hItem, 37))
		fOk = TRUE;
	ptHireling = UnitGetFromId(dwId, UNIT_MONSTER);
	if (!ptHireling)
		return FALSE;
	switch ((int)RosterPetsGetClass(dwId))
	{
	case 271:
		if (ITEMSIsA(hItem, 27))
			fOk = TRUE;
		break;
	case 338:
		if (ITEMSIsA(hItem, 33) || ITEMSIsA(hItem, 34))
			fOk = TRUE;
		break;
	case 359:
		if (ITEMSIsA(hItem, 2))
			fOk = TRUE;
		if (ITEMSIsA(hItem, 30) && !ITEMSGetTypeTwoHanded(hItem))
			fOk = TRUE;
		break;
	case 560:
		if (ITEMSIsA(hItem, 28) && !ITEMSGetTypeTwoHanded(hItem))
			fOk = TRUE;
		break;
	case 561:
		if (ITEMSIsA(hItem, 30))
			fOk = TRUE;
		break;
	}
	if (!fOk)
	{
		if (fSound)
			UnitSndPlayEventById(dwId, 1, 85);
	}
	else if (!ITEMSTestFitsInventorySpace(hItem, ptHireling, 0, NULL, NULL, NULL))
		fOk = FALSE;
	return fOk;
}

void __stdcall PartyOnHirelingMouseMove(_PARAMS *ptMsg)
{
	if (!GameIsExpansion())
		return;
	ptMsg->dwHandled = 0;
	sgfPartyHirelingHover = FALSE;
	if (!PartyTestOnHirelingIcon(ptMsg))
	{
		sgfPartyHirelingDropOk = FALSE;
		sgdwPartyHirelingHoverTick = 0;
		return;
	}
	if (!sgdwPartyHirelingHoverTick)
		sgdwPartyHirelingHoverTick = GetTickCount();
	if (!PartyGetCursorItem())
	{
		if (RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE) != -1)
		{
			sgfPartyHirelingHover = TRUE;
			if (GetTickCount() - sgdwPartyHirelingHoverTick >= 700)
				sgfPartyHirelingDropOk = TRUE;
		}
	}
	if (PartyTestHirelingItem(FALSE))
		sgfPartyHirelingDropOk = TRUE;
}

void __cdecl PartyToggleIcons(void)
{
	switch (sgnPetIconMode)
	{
	case 0:
		if (!GameGetGameType())
		{
			sgnPetIconMode = 2;
			sgdwPartyHirelingHoverTick = 0;
			UIChangeState(35, 1, 0);
		}
		else
		{
			sgnPetIconMode = 1;
			UIChangeState(35, 0, 0);
		}
		break;
	case 1:
		if (!GameGetGameType())
		{
			sgnPetIconMode = 0;
			UIChangeState(35, 0, 0);
		}
		else
		{
			sgnPetIconMode = 2;
			sgdwPartyHirelingHoverTick = 0;
			UIChangeState(35, 1, 0);
		}
		break;
	default:
		sgnPetIconMode = 0;
		UIChangeState(35, 0, 0);
		break;
	}
}

void __stdcall PartyOnHirelingButtonDown(_PARAMS *ptMsg)
{
	if (!GameIsExpansion())
		return;
	ptMsg->dwHandled = 0;
	if (!PartyTestOnHirelingIcon(ptMsg))
	{
		sgdwPartyHirelingHoverTick = 0;
		return;
	}
	if (!sgdwPartyHirelingHoverTick)
		sgdwPartyHirelingHoverTick = GetTickCount();
	if (GetTickCount() - sgdwPartyHirelingHoverTick >= 700)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		if (!UIGetState(35))
			return;
		if (UIGetState(36))
			return;
		if (RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE) == -1)
			return;
		UIChangeState(36, 0, 0);
	}
	sgdwPartyHirelingHoverTick = 0;
}

void __fastcall PartySetIconsShown(void)
{
	DWORD dwValue;

	sgnPetIconMode = 0;
	UIChangeState(35, 0, 0);
	dwValue = 0;
	SRegLoadValue("Diablo II", "PopupHireling", 0, &dwValue);
	if (!dwValue)
		sgbPartyPopupHireling = 1;
}
