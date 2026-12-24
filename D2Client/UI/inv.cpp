/* The statement logic of the functions that write an item's name, requirements, damage, defense and spell line, UIInvCalcDamage, UIInvFindOwnedSetItem, UIInvDrawHirelingStats, UIInvSetNPCTradeTabs, UIInvClickGridBox and the left click on the hireling's items follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define DataTblsGetSetItems_IN_FILE
#define UIInvCalcPercent_IN_FILE
#include <stdarg.h>
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\inv.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "D2Macros.h"
#include "D2Lang.h"
#include "CmnItems.h"
#include "char.h"

static DWORD sgdwInv100fabe0 = 1;
static DWORD sgdwInv100fabe4 = 1;
static int sgnInvTextX = -1;
static int sgnInvTextY = -1;
static int sgnInvTextLowX = -1;
static int sgnInvTextLowY = -1;
static int sgnInvPlaceX = -1;
static int sgnInvPlaceY = -1;
static DWORD sgdwInvStashId = 0xFFFFFFFF;
static BOOL __fastcall UIInvBodyLocOnRArm(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc);
static BOOL __fastcall UIInvBodyLocOnLArm(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc);
static BOOL __fastcall UIInvBodyLocOnOther(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc);

typedef BOOL (__fastcall *PFNINVBODYLOC)(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc);

static PFNINVBODYLOC sgapfnInvBodyLoc[11] =
{
	NULL,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnRArm,
	UIInvBodyLocOnLArm,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
};
static INVWEAPONCLASS sgatInvWeaponClass[15] =
{
	{ 26, 4085 },
	{ 28, 4078 },
	{ 30, 4079 },
	{ 32, 4080 },
	{ 38, 4081 },
	{ 44, 4082 },
	{ 33, 4083 },
	{ 27, 4084 },
	{ 34, 4086 },
	{ 35, 4087 },
	{ 67, 21258 },
	{ 88, 21258 },
	{ 68, 4085 },
	{ 25, 4085 },
	{ 57, 4077 },
};
static INVWEAPONCLASS sgatInvSpeedName[7] =
{
	{ 0, 4088 },
	{ 1, 4089 },
	{ 2, 4090 },
	{ 3, 4091 },
	{ 4, 4092 },
	{ 5, 4093 },
	{ 6, 4094 },
};
static int sgaanInvSpeed[18][5] =
{
	{ 1, 1, 1, 1, 1 },
	{ 1, 1, 1, 1, 1 },
	{ 1, 1, 1, 1, 1 },
	{ 1, 1, 2, 1, 1 },
	{ 2, 1, 2, 2, 1 },
	{ 2, 1, 2, 2, 2 },
	{ 2, 2, 3, 2, 2 },
	{ 3, 2, 3, 3, 2 },
	{ 3, 2, 3, 3, 3 },
	{ 3, 2, 4, 3, 3 },
	{ 4, 3, 4, 4, 3 },
	{ 4, 3, 4, 4, 4 },
	{ 4, 3, 5, 4, 4 },
	{ 5, 4, 5, 5, 4 },
	{ 5, 4, 5, 5, 5 },
	{ 5, 4, 5, 5, 5 },
	{ 5, 5, 5, 5, 5 },
	{ 5, 5, 5, 5, 5 },
};
static int sgaanInvSpeedColumn[7][2] = { { 0, 2 }, { 1, 4 }, { 1, 4 }, { 0, 3 }, { 0, 3 }, { 1, 4 }, { 0, 3 } };
struct INVPICPOS
{
	int nX;
	int nY;
};
static INVPICPOS sgatInvBodyPicPos[12] =
{
	{ 2, -2 },
	{ 0, -1 },
	{ -1, -4 },
	{ 0, -1 },
	{ -1, -2 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -2 },
	{ 0, -2 },
	{ -5, 4 },
	{ -5, 4 },
};
static INVTAB sgatInvTab[4] = { { 42, 20, 4036 }, { 121, 20, 4037 }, { 201, 20, 4037 }, { 281, 20, 4039 } };
static int sgnInvTabs = 4;
static int sgnInvPageTabRow = 3;
static int sgnInvPageTabs = 4;
static int sgaanInvPageTabX[4][4] =
{
	{ 273 }, { 169, 273 }, { 169, 221, 273 }, { 116, 169, 221, 273 },
};
struct INVHIRESTAT
{
	int nLeft;
	int nRight;
	int nY;
	int nMaxWidth;
	int nStat;
};
static INVHIRESTAT sgatInvHireStats[12] =
{
	{ 0, 120, 254, 0, 13 },
	{ 0, 175, 254, 0, 12 },
	{ 0, 305, 254, 0, 30 },
	{ 0, 154, 282, 48, 0 },
	{ 0, 154, 306, 48, 2 },
	{ 0, 154, 330, 48, 21 },
	{ 0, 154, 354, 48, 31 },
	{ 0, 309, 282, 48, 39 },
	{ 0, 309, 306, 48, 43 },
	{ 0, 309, 330, 48, 41 },
	{ 0, 309, 354, 48, 45 },
	{ 210, 305, 215, 0, 6 },
};
static int sgnInvUnused6fbb3b88 = -1;   /* STAND-IN: dead data (1.07 .data has a dword -1 behind the hireling table, in front of inv's literals; nothing references it) */
static INVRECTTXT sgtInvTrophyFrame;
static INVRECTTXT sgtNpcBox;
static INVGRIDTXT sgtInvHirelingSlotsInfo;
static INVGRIDTXT sgtPlayerCells;
static INVGRIDTXT sgtInvBankGrid;
static INVRECTTXT sgtInvGuildBoundsTxt;
static INVRECTTXT sgtInvBigBankRect;
static INVGRIDTXT sgtBigBankSlots;
static BYTE sgabInvDrawColors[5];
static INVRECTTXT sgtHireRect;
static DWORD sgdwInv1013d9f8;
static INVRECTTXT sgtBankFrameInfo;
static INVPAGETAB sgatInvTabs[4];
static INVGRIDTXT sgtInvTrade1Grid;
static INVRECTTXT sgtTradeLeftBounds;
static INVGRIDTXT sgtTrophyLayout;
static INVGRIDTXT sgtTrade2Cells;
static INVRECTTXT sgtInvCubeRectTxt;
static ButtonWrapper *sgpInvGuildPostsAcceptButton;
static INVRECTTXT sgtTradeHisRect;
static DWORD sgdwInv1013dae0;
static EditBoxWrapper *sgpInvGuildPostEdit;
static ListBoxWrapper *sgpInvGuildPostsListBoxWrapper;
static INVGRIDTXT sgtGuildGridInfo;
static int sgnInvPointX;
static HCELFILE sghInv6fbf69fc;
static int sgnInv1013db10;
static INVGRIDTXT sgtStoreSlotsInfo;
static INVGRIDTXT sgtHoradricCubeGridTxt;
static DIALOG *sgpInvGuildWindow;
static INVRECTTXT sgtInvPlayerBox;
static BOOL sgfInvRowsCopied = 0;
static BOOL sgfInvNpcRowsCopied = 0;
static DWORD sgdwInvPlace = 0;
static DWORD sgdwInv1013db6c = 0;
static DWORD sgdwInv1013db70 = 0;
static int sgInventoryMode = 0;
static UNIT *sghSelItem = 0;
static UNIT *sghInv1013db7c = 0;
static DWORD sgdwInvUnused6fbf8a70 = 0;
static DWORD sgdwInvUnused6fbf8a74 = 0;
static BYTE sgbInvPage = 0;
static DWORD sgdwInv1013db8c = 0;
static BYTE sgbNPCMaxPages = 0;
static DWORD sgdwInv1013db94 = 0;
static DWORD sgdwInv1013db98 = 0;
static DWORD sgdwInv1013db9c = 0;
static DWORD sgdwInv1013dba0 = 0;
static HCELFILE sghInv1013dba4 = 0;
static DWORD sgdwInvBodyLoc = 0;
static HCELFILE sghInv1013dbac = 0;
static HCELFILE sghInv1013dbb0 = 0;
static HCELFILE sghInv1013dbb4 = 0;
static HCELFILE sghInv1013dbb8 = 0;
static HCELFILE sghInvGoldButton = 0;
static HCELFILE sghInv6fbf8ab8 = 0;
static HCELFILE sghInvBankTabs = 0;
static int sgnInv1013dbc8 = 0;
static DWORD sgdwInv1013dbcc = 0;
static DWORD sgdwInv6fbf8ac8 = 0;
static int sgnInvWeaponTab = 0;
static BOOL sgfInvCubeFromStash = 0;
static BOOL sgfInvCubeClosed = 0;
static INVBODYLOCTXT sgatInvBodyLocs[11] = { 0 };
static INVBODYLOCTXT sgatInvHireBodyLocs[11] = { 0 };
static int sgnInvRowsResolution = 0;
static DWORD sgdwInv1013dcac = 0;
static DWORD sgdwInv1013dcb0 = 0;
static DWORD sgdwInv1013dcb4 = 0;
static DWORD sgdwInv1013dcb8 = 0;
static DWORD sgdwInv1013dcbc = 0;
static DWORD sgdwInv1013dcc0 = 0;
static DWORD sgdwInvTradeHold = 0;
static DWORD sgdwInv1013dcc4 = 0;
static DWORD sgdwInv1013dcc8 = 0;
static DWORD sgdwInv1013dccc = 0;
static DWORD sgdwInv1013dcd0 = 0;
static DWORD sgdwInv1013dcd4 = 0;
static DWORD sgdwInv1013dcd8 = 0;
static DWORD sgdwInv1013dcdc = 0;
static DWORD sgdwInv1013dce0 = 0;
static DWORD sgdwInv1013dce4 = 0;
static DWORD sgdwInv1013dce8 = 0;
static DWORD sgdwInv1013dcec = 0;
static DWORD sgdwInv1013dcf0 = 0;
static DWORD sgdwInv1013dcf4 = 0;
static DWORD sgdwInv1013dcf8 = 0;
static DWORD sgdwInvUnused6fbf8ce4 = 0;
static HCELFILE sgahInvPics[7] = { 0 };
static HCELFILE sghInvWeaponTab = 0;
static HCELFILE sghInvNpcInv = 0;
static HCELFILE sghInv6fbf8d0c = 0;
static DWORD sgdwInv1013dd1c = 0;
static DWORD sgdwInv1013dd20 = 0;
static DWORD sgadwInvUnused6fbf8d18[2] = { 0 };   /* STAND-IN: dead data: 8 bytes in 1.10, 4 in 1.09d; one variable (with two UIInvDrawDesc turns, a numbering tie) */
static DWORD sgdwInv1013dd28 = 0;
static DWORD sgdwInv6fbf8d28 = 0;
static DWORD sgdwInvRecipeColor = 0;

void __fastcall UIInvCutTextAfterTag(Unicode *pwszText, const Unicode *pwszTag);	/* FIT: this and the next two are not needed (each stands in front of its first use); UIInvDrawDesc needs their 9 names */
const Unicode *__fastcall UIInvGetTextAfterEndTag(const Unicode *pwszText);
void __fastcall UIInvReplaceTextArgument(Unicode *pwszText, int nIndex, const Unicode *pwszArg);
static void __fastcall UIInvDrawGridBoxes(INVGRIDTXT *ptGrid, int dwX, int dwY, BYTE bWidth, BYTE bHeight, int nColor);
static void __fastcall UIInvWriteQuantityName(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteDurability(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSocketed(UNIT *hItem, Unicode *pwszText);
static void __fastcall UIInvWriteRequiredLevel(Unicode *pwszText, int nValue);
static void __fastcall UIInvWriteRequiredStrength(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus);
static void __fastcall UIInvWriteRequiredDexterity(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus);
static void __fastcall UIInvWriteDamage(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteBlockChance(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSmiteDamage(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteDefense(UNIT *ptUnit, UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteQuantity(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static Unicode *__fastcall UIInvWriteAttackSpeed(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSpellLine(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteNamePrice(const Unicode *pwszName, Unicode *pwszText);
static void __fastcall UIInvWriteGemEffect(Unicode *pwszText);
static void __fastcall UIInvDrawBookDesc(void);
static void __fastcall UIInvDrawItemDesc(UNIT *ptUnit);
static void __fastcall UIInvClearTab(int nTab);
static BOOL __fastcall UIInvClickGridBox(UNIT *ptPlayer, INVENTORY *hInventory, int nX, int nY, DWORD dwKeyFlags, INVGRIDTXT *ptGrid, BYTE bPage);
static void __fastcall UIInvSelectGridPlace(UNIT *ptPlayer, INVENTORY *hInventory, UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, BYTE bPage);
static BOOL __fastcall UIInvUseItemAt(UNIT *ptPlayer, INVENTORY *hInventory, int nX, int nY, BYTE bPage);
static void __fastcall UIInvSelectNPCTradePage(BYTE bPage);
#define PLAYERCLASS_AMAZON	0
#define ITEMTYPE_GEM		20
#define ITEMTYPE_BOOK		18
#define ITEMTYPE_SOCKETFILLER_TYPE	53
#define BUYSELL_VERIFY		5
#define BUYSELL_WAITING_FOR_RESULTS	6
#define BUYSELL_DISPLAYING_RESULTS	7
#define MAX_INV_PAGES		5
#define INV_CODE_BOX		544763746
#define INV_CODE_EAR		544366949
#define INV_TYPE_16		22

void __fastcall UIInvCutTextAfterTag(Unicode *pwszText, const Unicode *pwszTag)
{
	WORD wszOpen[3];
	const Unicode *pwszFrom;
	int nLength;

	wszOpen[0] = '[';
	wszOpen[1] = 0;
	Unicode wszPart[100];
	pwszFrom = Unicode::strstr(pwszText, pwszTag);
	if (pwszFrom == NULL)
		return;
	pwszFrom += 4;
	nLength = Unicode::strlen(pwszFrom);
	nLength -= Unicode::strlen(Unicode::strstr(pwszFrom, (Unicode *)wszOpen));
	Unicode::strncpy(wszPart, pwszFrom, nLength);
	Unicode::strcpy(pwszText, wszPart);
}

const Unicode * __fastcall UIInvGetTextAfterEndTag(const Unicode *pwszText)
{
	int n;

	n = Unicode::strlen(pwszText);
	while (n > 0 && pwszText[n] != ']')
		n--;
	if (pwszText[n] == ']' && n >= 3 && pwszText[n - 3] == '[')
		return &pwszText[n + 1];
	return pwszText;
}

void __fastcall UIInvReplaceTextArgument(Unicode *pwszText, int nIndex, const Unicode *pwszArg)
{
	DWORD dwDigit;
	int nLen;
	int i;
	Unicode *pLast;

	Unicode wszOut[400];
	dwDigit = (DWORD)(nIndex + '0');
	nLen = Unicode::strlen(pwszText);
	for (i = 0; i < nLen - 1; i++)
	{
		if (pwszText[i] == '%' && (DWORD)pwszText[i + 1] == dwDigit)
		{
			Unicode::strcat(wszOut, pwszArg);
			pLast = &wszOut[Unicode::strlen(wszOut) - 1];
			if (*(WORD *)pLast == ' ' && pwszText[i + 2] == ' ')
				Unicode::strcat(wszOut, &pwszText[i + 3]);
			else
				Unicode::strcat(wszOut, &pwszText[i + 2]);
			Unicode::strcpy(pwszText, wszOut);
			return;
		}
		(wszOut)[i] = pwszText[i];
	}
}

void __cdecl UIInvFormatText(Unicode *pwszDest, const Unicode *pwszFormat, ...)
{
	const Unicode *pwszColon;
	const Unicode *pwszFrom;
	const Unicode *pwszFound;
	Unicode *pwszGender;
	va_list ap;
	int nArgs;
	int nGender;
	int nNoun;
	int k;

	if (pwszFormat == NULL)
		return;
	Unicode awszArgs[10][200];

	nArgs = 0;
	va_start(ap, pwszFormat);
	for (pwszFrom = va_arg(ap, const Unicode *); pwszFrom != NULL; pwszFrom = va_arg(ap, const Unicode *))
		Unicode::strcpy(awszArgs[nArgs++], pwszFrom);
	va_end(ap);
	pwszColon = Unicode::strchr(pwszFormat, Unicode(':'));
	if (pwszColon != NULL)
	{
		Unicode wszMs[5] = { '[', 'm', 's', ']', 0 };

		nGender = -1;
		pwszFound = Unicode::strchr(pwszFormat, Unicode('a'));
		if (pwszFound != NULL && pwszFound < pwszColon)
			nGender = pwszFound[1] - '0';
		nNoun = -1;
		pwszFound = Unicode::strchr(pwszFormat, Unicode('n'));
		if (pwszFound != NULL && pwszFound < pwszColon)
			nNoun = pwszFound[1] - '0';
		if (nGender != -1)
		{
			if (nNoun != -1)
			{
				Unicode wszTag[5];

				if (awszArgs[nNoun][0].wUnit == '[')
				{
					Unicode::strncpy(wszTag, awszArgs[nNoun], 4);
					Unicode::strcpy(awszArgs[nNoun], &awszArgs[nNoun][4]);
				}
				else
					Unicode::strcpy(wszTag, wszMs);
				pwszGender = awszArgs[nGender];
				if (pwszGender[0] == '[')
					UIInvCutTextAfterTag(pwszGender, wszTag);
			}
			else
				UIInvCutTextAfterTag(awszArgs[nGender], wszMs);
		}
		else if (nNoun != -1)
			Unicode::strcpy(awszArgs[nNoun], &awszArgs[nNoun][4]);
		Unicode::strcpy(pwszDest, pwszColon + 1);
	}
	else
		Unicode::strcpy(pwszDest, pwszFormat);
	for (k = 0; k < nArgs; k++)
		UIInvReplaceTextArgument(pwszDest, k, awszArgs[k]);
}

void __fastcall UIInvInitColors(void)
{
	sgabInvDrawColors[0] = D2WinPaletteGetColor(128, 0, 0);
	sgabInvDrawColors[1] = D2WinPaletteGetColor(0, 128, 0);
	sgabInvDrawColors[2] = D2WinPaletteGetColor(0, 0, 128);
	sgabInvDrawColors[3] = D2WinPaletteGetColor(128, 128, 0);
	sgabInvDrawColors[4] = D2WinPaletteGetColor(128, 64, 64);
}

BOOL __fastcall UIInvTestPointInPanel(int nX, int nY)
{
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
		return TRUE;
	return FALSE;
}

static inline const Unicode *UIInvClassName(DWORD nClass)
{
#line 1690
	D2ASSERT(nClass >= PLAYERCLASS_AMAZON && nClass < NUM_PLAYERCLASS);
	switch (nClass)
	{
	case 0:
		return StrGetStringByIndex(4011);
	case 1:
		return StrGetStringByIndex(4010);
	case 2:
		return StrGetStringByIndex(4009);
	case 3:
		return StrGetStringByIndex(4008);
	case 4:
		return StrGetStringByIndex(4007);
	case 5:
		return StrGetStringByIndex(10097);
	case 6:
		return StrGetStringByIndex(10098);
	}
	return NULL;
}

static __inline void UIInvPersonalizeName(UNIT *ptItem, Unicode *pwszName)
{
#line 1768
	if (ITEMSDataTestFlags(ptItem, 16777216))
	{
		int nQuality = ITEMSDataGetModType(ptItem);

		if (nQuality < 5 || nQuality > 9)
		{
			Unicode wszOwner[512];
			Unicode wszOut[512];
			Unicode wszUnused[32];

			Unicode::win2Unicode(wszOwner, (const char *)ITEMSGetNameBuffer(ptItem), 32);
			Unicode::Personalize(wszOut, wszOwner, pwszName, 512, (ELANGUAGE)StrGetUseLanguage());
			Unicode::strcpy(pwszName, wszOut);
		}
	}
}

static __inline BOOL UIInvPersonalizeText(UNIT *ptItem, Unicode *pwszDest, const Unicode *pwszText)
{
#line 1801
	if (!ITEMSDataTestFlags(ptItem, 16777216))
		return FALSE;
	Unicode wszOwner[512];
	Unicode wszUnused[512];
	Unicode wszUnused2[32];

	Unicode::win2Unicode(wszOwner, (const char *)ITEMSGetNameBuffer(ptItem), 32);
	Unicode::Personalize(pwszDest, wszOwner, pwszText, 512, (ELANGUAGE)StrGetUseLanguage());
	return TRUE;
}

void __fastcall UIInvWriteItemName(UNIT *ptItem, Unicode *pwszName, int MaxLen)
{
	ITEMSTXT *ptItemStats;
	LOWQUALITYITEMSTXT *pPrefix;
	MONSTATS *ptMonStats;
	RAREAFFIXTXT *ptRarePrefix;
	RAREAFFIXTXT *ptRareSuffix;
	MAGICAFFIXTXT *ptMagicPrefix;
	MAGICAFFIXTXT *ptMagicSuffix;
	UNIQUEITEMSTXT *ptUnique;
	SETITEMSTXT *ptSet;
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	const Unicode *pwszArg;
	INVENTORY *hSockets;
	int nType;
	int nString;
	int Len;
	int nAffix;

	if (ptItem == NULL)
		return;
	Unicode wszFirst[512];
	Unicode wszSecond[512];
	Unicode wszBuilt[512];
	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	Len = 0;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(ptItem));
#line 1840
	D2ASSERT(ptItemStats);
	nType = (int)ITEMSGetType(ptItem);
#line 1843
	if (ITEMSDataTestFlags(ptItem, 67108864))
	{
		Unicode wszBase[512];

		Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
		Unicode::strcpy(wszFirst, UIInvGetTextAfterEndTag(wszBase));
		Unicode::strcat(wszFirst, pwszF9e);
		pwszArg = StrGetStringByIndex(ITEMSDataGetMagicPrefixAt(ptItem, 0));
		if (pwszArg != NULL)
			Unicode::strcpy(wszSecond, pwszArg);
		else
			Unicode::strcpy(wszSecond, pwszF9b);
		Unicode::strcat(wszBuilt, wszSecond);
		UIPrependColorCode(wszBuilt, 4);
		Unicode::strcat(pwszName, wszFirst);
		Unicode::strcat(pwszName, wszBuilt);
	}
#line 1862
	else if (ITEMSDataTestFlags(ptItem, 16))
	{
		switch (ITEMSDataGetModType(ptItem))
		{
		case 1:
			pPrefix = (LOWQUALITYITEMSTXT *)ItemTblsGetLowQualityItem(ITEMSDataGetUniqueOrSetRow(ptItem));
			if (pPrefix != NULL)
				UIInvFormatText(pwszName, StrGetStringByIndex(1712), StrGetStringByIndex(pPrefix->wNameString), StrGetStringByIndex(ptItemStats->namestr), NULL);
			break;
		case 2:
			if (ITEMSIsA(ptItem, 22) || ITEMSIsA(ptItem, 18))
			{
				switch (ITEMSDataGetMagicSuffixAt(ptItem, 0))
				{
				case 0:
					nString = 2199;
					if (nType != 18)
						nString = 2200;
					Unicode::strcpy(pwszName, StrGetStringByIndex(nString));
					break;
				case 1:
					nString = 2201;
					if (nType != 18)
						nString = 2202;
					Unicode::strcpy(pwszName, StrGetStringByIndex(nString));
					break;
				}
			}
			else if (ITEMSIsA(ptItem, 7))
			{
				char szText[18] = {0};
				Unicode wszOwner[256];
				Unicode wszLevel[3];

				SStrPrintf(szText, 3, "%d", ITEMSDataGetEarLevel(ptItem));
				Unicode::win2Unicode(wszLevel, szText, 3);
				Unicode wszUnused[256];
				char szName[18];

				strcpy(szName, (const char *)ITEMSGetNameBuffer(ptItem));
				Unicode::win2Unicode(wszOwner, szName, 256);
#line 1907
				if (ITEMSDataTestFlags(ptItem, 32768))
				{
					Unicode::strcpy(pwszName, StrGetStringByIndex(5126));
					Unicode::strcat(pwszName, pwszF9e);
					Unicode::strcat(pwszName, StrGetStringByIndex(4141));
					Unicode::strcat(pwszName, pwszF9b);
					Unicode::strcat(pwszName, wszLevel);
				}
				else
				{
					Unicode::strcpy(pwszName, StrGetStringByIndex(4141));
					Unicode::strcat(pwszName, pwszF9b);
					Unicode::strcat(pwszName, wszLevel);
				}

				Unicode::strcat(pwszName, pwszF9e);
				Unicode::strcat(pwszName, UIInvClassName(ITEMSDataGetUniqueOrSetRow(ptItem)));
				Unicode::strcat(pwszName, pwszF9e);
				Unicode wszText[100] = {0};
				Unicode wszBase[512];

				Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
				Unicode::Personalize(wszText, wszOwner, wszBase, 100, (ELANGUAGE)StrGetUseLanguage());
				Unicode::strcat(pwszName, wszText);
			}
			else if (ITEMSIsA(ptItem, 40))
			{
				ptMonStats = DataTblsGetMonStats(ITEMSDataGetUniqueOrSetRow(ptItem));
				UIInvFormatText(pwszName, StrGetStringByIndex(1716), StrGetStringByIndex(ptMonStats->NameStr), StrGetStringByIndex(ptItemStats->namestr), NULL);
			}
			else
			{
				hSockets = ptItem->ptInventory;
#line 1943
				if (ITEMSDataTestFlags(ptItem, 2048) && hSockets != NULL && INVENTORYGetCategoryListCount(hSockets))
					UIInvFormatText(pwszName, StrGetStringByIndex(1715), StrGetStringByIndex(1728), StrGetStringByIndex(ptItemStats->namestr), NULL);
				else
				{
					Unicode wszBase[512];

					Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
					Unicode::strcpy(pwszName, UIInvGetTextAfterEndTag(wszBase));
				}
			}
			break;
		case 3:
			UIInvFormatText(pwszName, StrGetStringByIndex(1711), StrGetStringByIndex(1727), StrGetStringByIndex(ptItemStats->namestr), NULL);
			break;
		case 6:
		case 8:
		case 9:
			{
			nAffix = ITEMSDataGetRarePrefix(ptItem);
			ptRarePrefix = (RAREAFFIXTXT *)ItemTblsGetRareAffix(nAffix);
			nAffix = ITEMSDataGetRareSuffix(ptItem);
			ptRareSuffix = (RAREAFFIXTXT *)ItemTblsGetRareAffix(nAffix);
			if (ptRarePrefix != NULL)
			{
				if (ptRarePrefix->wNameString)
				{
					Len = Unicode::strlen(StrGetStringByIndex(ptRarePrefix->wNameString));
					Unicode::strcpy(wszFirst, StrGetStringByIndex(ptRarePrefix->wNameString));
				}
				else
				{
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptRarePrefix->name);
					strcat(szAffix, ")");
					Len = strlen(szAffix);
					Unicode::toUnicode(wszFirst, szAffix, 512);
				}
			}
			else
				wszFirst[0] = 0;
			if (ptRareSuffix != NULL)
			{
				if (ptRareSuffix->wNameString)
				{
					Len += Unicode::strlen(StrGetStringByIndex(ptRareSuffix->wNameString));
					if (ptRarePrefix != NULL)
						Unicode::strcat(wszSecond, StrGetStringByIndex(ptRareSuffix->wNameString));
					else
						Unicode::strcpy(wszSecond, StrGetStringByIndex(ptRareSuffix->wNameString));
				}
				else
				{
					Unicode wszSuffix[512];
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptRareSuffix->name);
					strcat(szAffix, ")");
					Unicode::toUnicode(wszSuffix, szAffix, 512);
					Len += Unicode::strlen(wszSuffix);
					if (ptRarePrefix != NULL)
						Unicode::strcat(wszSecond, wszSuffix);
					else
						Unicode::strcpy(wszSecond, wszSuffix);
				}
			}
			else
				wszSecond[0] = 0;
			Len += Unicode::strlen(StrGetStringByIndex(ptItemStats->namestr)) + 3;
#line 2080
			D2ASSERT(Len < MaxLen); D2ASSERT(Len < MaxLen);
			Unicode wszBase[512];

			Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
			Unicode::strcpy(wszBuilt, UIInvGetTextAfterEndTag(wszBase));
			Unicode::strcat(wszBuilt, pwszF9e);
			Unicode wszText[200] = {0};
			UIInvFormatText(wszText, StrGetStringByIndex(1718), wszFirst, wszSecond, NULL);
			Unicode wszOwned[512];
			if (UIInvPersonalizeText(ptItem, wszOwned, wszText))
				Unicode::strcat(wszBuilt, wszOwned);
			else
				Unicode::strcat(wszBuilt, wszText);
			Unicode::strcat(pwszName, wszBuilt);
			}
			break;
		case 7:
			{
			Unicode wszBase[512];

			Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
			if ((int)ITEMSDataGetUniqueOrSetRow(ptItem) < 0)
			{
				Unicode::strcpy(pwszName, UIInvGetTextAfterEndTag(wszBase));
				break;
			}
			ptUnique = DataTblsGetUniqueItems(ITEMSDataGetUniqueOrSetRow(ptItem));
			if (ptUnique == NULL)
			{
				Unicode::strcpy(pwszName, UIInvGetTextAfterEndTag(wszBase));
				break;
			}
			if (!ptItemStats->SkipName)
			{
				Unicode::strcpy(pwszName, UIInvGetTextAfterEndTag(wszBase));
				Unicode::strcat(pwszName, pwszF9e);
			}
			Unicode wszOwned[512];

			if (UIInvPersonalizeText(ptItem, wszOwned, UIInvGetTextAfterEndTag(StrGetStringByIndex(ptUnique->wNameString))))
				Unicode::strcat(pwszName, wszOwned);
			else
				Unicode::strcat(pwszName, UIInvGetTextAfterEndTag(StrGetStringByIndex(ptUnique->wNameString)));
			}
			break;
		case 5:
			ptSet = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(ptItem));
			if (ptSet != NULL)
			{
				Unicode wszBase[512];

				Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
				Unicode::strcpy(pwszName, UIInvGetTextAfterEndTag(wszBase));
				Unicode::strcat(pwszName, pwszF9e);
				if (ptSet->wNameString)
				{
					Unicode wszOwned[512];
					Unicode wszSetName[512];

					Unicode::strcpy(wszSetName, StrGetStringByIndex(ptSet->wNameString));
					if (UIInvPersonalizeText(ptItem, wszOwned, wszSetName))
						Unicode::strcat(pwszName, wszOwned);
					else
					{
						Unicode wszText[100] = {0};

						UIInvFormatText(wszText, StrGetStringByIndex(10089), wszSetName, NULL);
						Unicode::strcat(pwszName, wszText);
					}
				}
			}
			break;
		case 4:
			nAffix = ITEMSDataGetMagicPrefixAt(ptItem, 0);
			ptMagicPrefix = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nAffix);
			nAffix = ITEMSDataGetMagicSuffixAt(ptItem, 0);
			ptMagicSuffix = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nAffix);
			if (ptMagicPrefix != NULL)
			{
				if (ptMagicPrefix->wNameString)
				{
					Len = Unicode::strlen(StrGetStringByIndex(ptMagicPrefix->wNameString));
					Unicode::strcpy(wszFirst, StrGetStringByIndex(ptMagicPrefix->wNameString));
				}
				else
				{
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptMagicPrefix->name);
					strcat(szAffix, ")");
					Len = strlen(szAffix);
					Unicode::toUnicode(wszFirst, szAffix, 512);
				}
			}
			else
				wszFirst[0] = 0;
			if (ptMagicSuffix != NULL)
			{
				if (ptMagicSuffix->wNameString)
				{
					Len += Unicode::strlen(StrGetStringByIndex(ptMagicSuffix->wNameString));
					Unicode::strcat(wszSecond, StrGetStringByIndex(ptMagicSuffix->wNameString));
				}
				else
				{
					Unicode wszSuffix[512];
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptMagicSuffix->name);
					strcat(szAffix, ")");
					Len += strlen(szAffix);
					Unicode::toUnicode(wszSuffix, szAffix, 512);
					Unicode::strcat(wszSecond, wszSuffix);
				}
			}
			else
				wszSecond[0] = 0;
			Len += Unicode::strlen(StrGetStringByIndex(ptItemStats->namestr)) + 3;

#line 2243
			D2ASSERT(Len < MaxLen); D2ASSERT(Len < MaxLen);
			UIInvFormatText(pwszName, StrGetStringByIndex(1714), wszFirst, StrGetStringByIndex(ptItemStats->namestr), wszSecond, NULL);
			break;
		default:
#line 2252
			D2ASSERT(0);
			break;
		}
	}
	else
	{
		Unicode wszBase[512];

		Unicode::strcpy(wszBase, StrGetStringByIndex(ptItemStats->namestr));
		Unicode::strcpy(pwszName, UIInvGetTextAfterEndTag(wszBase));
	}
	UIInvPersonalizeName(ptItem, pwszName);
	UIIdentity((DWORD)pwszName);
	if (ptItemStats->quest)
	{
		if (ptItemStats->questdiffcheck && (int)StatsUnitGetValue(ptItem, 356, 0) < GameGetDifficulty())
			UIPrependColorCode(pwszName, 1);
		else if (ptItemStats->code != 543647084)
			UIPrependColorCode(pwszName, 4);
	}
}

void __fastcall UIInvLoadPictures(void)
{
	sgahInvPics[0] = UILoadCel("Panel\\inv_armor");
	sgahInvPics[1] = UILoadCel("Panel\\inv_belt");
	sgahInvPics[2] = UILoadCel("Panel\\inv_boots");
	sgahInvPics[3] = UILoadCel("Panel\\inv_helm_glove");
	sgahInvPics[4] = UILoadCel("Panel\\inv_ring_amulet");
	sgahInvPics[5] = UILoadCel("Panel\\inv_weapons");
	sgahInvPics[6] = UILoadCel("Panel\\tradebtn");
	sghInvGoldButton = UILoadCel("Panel\\goldcoinbtn");
	if (FogIsExpansion() && GameIsExpansion())
	{
		sghInvWeaponTab = UILoadCel("Panel\\invchar6Tab");
		sgnInvWeaponTab = 0;
		sghInvNpcInv = UILoadCel("Panel\\NPCInv");
	}
	else
	{
		sghInvWeaponTab = NULL;
		sgnInvWeaponTab = 0;
		sghInvNpcInv = NULL;
	}
}

void __fastcall UIInvUnloadPictures(void)
{
	if (sghInv1013dba4 != NULL)
	{
		ArchiveFreeCel(sghInv1013dba4);
		sghInv1013dba4 = NULL;
	}
	if (sgahInvPics[0])
	{
		ArchiveFreeCel(sgahInvPics[0]);
		sgahInvPics[0] = NULL;
	}
	if (sgahInvPics[1])
	{
		ArchiveFreeCel(sgahInvPics[1]);
		sgahInvPics[1] = NULL;
	}
	if (sgahInvPics[2])
	{
		ArchiveFreeCel(sgahInvPics[2]);
		sgahInvPics[2] = NULL;
	}
	if (sgahInvPics[3])
	{
		ArchiveFreeCel(sgahInvPics[3]);
		sgahInvPics[3] = NULL;
	}
	if (sgahInvPics[4])
	{
		ArchiveFreeCel(sgahInvPics[4]);
		sgahInvPics[4] = NULL;
	}
	if (sgahInvPics[5])
	{
		ArchiveFreeCel(sgahInvPics[5]);
		sgahInvPics[5] = NULL;
	}
	if (sgahInvPics[6])
	{
		ArchiveFreeCel(sgahInvPics[6]);
		sgahInvPics[6] = NULL;
	}
	if (sghInvGoldButton != NULL)
	{
		ArchiveFreeCel(sghInvGoldButton);
		sghInvGoldButton = NULL;
	}
	if (FogIsExpansion() && GameIsExpansion() && sghInvWeaponTab != NULL)
	{
		ArchiveFreeCel(sghInvWeaponTab);
		sghInvWeaponTab = NULL;
	}
	if (sghInvNpcInv != NULL)
	{
		ArchiveFreeCel(sghInvNpcInv);
		sghInvNpcInv = NULL;
	}
	if (sghInv6fbf8d0c != NULL)
	{
		ArchiveFreeCel(sghInv6fbf8d0c);
		sghInv6fbf8d0c = NULL;
	}
	sgahInvPics[0] = NULL;
	sgahInvPics[1] = NULL;
	sgahInvPics[2] = NULL;
	sgahInvPics[3] = NULL;
	sgahInvPics[4] = NULL;
	sgahInvPics[5] = NULL;
	sgahInvPics[6] = NULL;
	sghInvGoldButton = NULL;
}

static void __fastcall UIInvDrawTransmuteDesc(void)
{
	const Unicode *pwszF9e;
	ITEMSTXT *ptOldItemStats;
	ITEMSTXT *ptNewItemStats;
	int nIndex;
	int nWidth;
	int nHeight;

	Unicode wszText[1024];
	pwszF9e = StrGetStringByIndex(3998);
	if (!ITEMSTestTypeTransmogrify(sghSelItem))
		return;
	ptOldItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(sghSelItem));
#line 3676
	D2ASSERT(ptOldItemStats);
	nIndex = 0;
	ptNewItemStats = (ITEMSTXT *)ItemTblsFindItemByCode(ptOldItemStats->TMogType, &nIndex);
	D2ASSERT(ptNewItemStats);
	Unicode::strcpy(wszText, StrGetStringByIndex(5387));
	Unicode::strcpy(wszText, StrGetStringByIndex(ptNewItemStats->namestr));
	Unicode::strcat(wszText, pwszF9e);
	Unicode::strcat(wszText, StrGetStringByIndex(5387));
	Unicode::strcat(wszText, pwszF9e);
	Unicode wszName[128];
	UIInvWriteItemName(sghSelItem, wszName, 128);
	UIIdentity((DWORD)wszName);
	Unicode::strcat(wszText, wszName);
	Unicode wszLines[1024] = { 0 };
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice(wszText, wszLines);
	else
		Unicode::strcpy(wszLines, wszText);
	UIIdentity((DWORD)wszLines);
	D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, 0, 0);
	else
		D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, 0, 0);
}

static __inline void UIInvWriteRunes(INVENTORY *hInventory, Unicode *pwszText)
{
	Unicode wszRune[6];
	BOOL fFound = FALSE;
	const Unicode *pwszF9e;
	UNIT *hNode;
	UNIT *ptRune;
	GEMSTXT *ptGem;
	int nGem;

	pwszF9e = StrGetStringByIndex(3998);
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode != NULL; hNode = INVENTORYNodeGetNext(hNode))
	{
		ptRune = (UNIT *)INVENTORYNodeGetKeyA(hNode);
		if (ptRune == NULL)
			break;
		if (!ITEMSIsA(ptRune, 74))
			continue;
		nGem = ((ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(ptRune)))->gemoffset;
		if (nGem <= 0)
			continue;
		ptGem = (GEMSTXT *)ItemTblsGetGem(nGem);
		if (ptGem == NULL)
			continue;
		if (!fFound)
		{
			fFound = TRUE;
			Unicode::strcat(pwszText, StrGetStringByIndex(20506));
		}
		Unicode::toUnicode(wszRune, ptGem->letter, 6);
		Unicode::strcat(pwszText, wszRune);
	}
	if (fFound)
	{
		Unicode::toUnicode(wszRune, "'", 5);
		Unicode::strcat(pwszText, wszRune);
		Unicode::strcat(pwszText, pwszF9e);
	}
}

static __inline void UIInvWriteCharm(Unicode *pwszText)
{
	const Unicode *pwszF9e;

	pwszF9e = StrGetStringByIndex(3998);
	Unicode::strcat(pwszText, StrGetStringByIndex(20438));
	Unicode::strcat(pwszText, pwszF9e);
}

static __inline void UIInvDrawWeaponTabHint(void)
{
	int nX;
	int nY;

	if (!FogIsExpansion() || !GameIsExpansion())
		return;
	nY = (int)CursorGetY();
	nX = (int)CursorGetX();
	if (nX >= sgatInvBodyLocs[5].Left && nX <= sgatInvBodyLocs[5].Right && nY >= sgatInvBodyLocs[5].Top - 24 && nY < sgatInvBodyLocs[5].Top || nX >= sgatInvBodyLocs[4].Left && nX <= sgatInvBodyLocs[4].Right && nY >= sgatInvBodyLocs[4].Top - 24 && nY < sgatInvBodyLocs[4].Top)
	{
		Unicode wszHint[512];

		Unicode::strcpy(wszHint, StrGetStringByIndex(22726));
		if (UICmdTblFindKey(44, 1) != 65535)
		{
			Unicode::strcat(wszHint, StrGetStringByIndex(3997));
			Unicode::strcat(wszHint, UICmdTblFormatKeyShortName(44, 1));
		}
		else if (UICmdTblFindKey(44, 0) != 65535)
		{
			Unicode::strcat(wszHint, StrGetStringByIndex(3997));
			Unicode::strcat(wszHint, UICmdTblFormatKeyShortName(44, 0));
		}
		nX = 368;
		if ((int)CursorGetX() > gnUiPanelX + 500)
			nX = 600;
		D2WinFontSetHoverText(wszHint, nX + gnUiPanelX, 21 - gnUiPanelY, 0, 1);
	}
}

static void __fastcall UIInvCopyInventoryRows(void)
{
	DWORD dwId;
	DWORD dwRecord;
	UNIT *ptUnit;

	if (gnResolution != sgnInvRowsResolution)
	{
		sgnInvRowsResolution = gnResolution;
		sgfInvRowsCopied = FALSE;
		sgfInvNpcRowsCopied = FALSE;
	}
	if (!sgfInvRowsCopied)
	{
		dwRecord = UnitGetInvRecordIndex(UnitGetPlayer(), 0, GameIsExpansion());
		InvTblsGetInvRect(dwRecord, gnResolution, &sgtInvPlayerBox);
		InvTblsGetGrid(dwRecord, gnResolution, &sgtPlayerCells);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[4], 0);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[3], 1);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[5], 2);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[1], 3);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[2], 4);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[6], 5);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[7], 6);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[8], 7);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[9], 8);
		InvTblsGetBodyLoc(dwRecord, gnResolution, &sgatInvBodyLocs[10], 9);
		InvTblsGetInvRect(13, gnResolution, &sgtHireRect);
		InvTblsGetGrid(13, gnResolution, &sgtInvHirelingSlotsInfo);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[4], 0);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[3], 1);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[5], 2);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[1], 3);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[2], 4);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[6], 5);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[7], 6);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[8], 7);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[9], 8);
		InvTblsGetBodyLoc(13, gnResolution, &sgatInvHireBodyLocs[10], 9);
		InvTblsGetInvRect(6, gnResolution, &sgtTradeLeftBounds);
		InvTblsGetGrid(6, gnResolution, &sgtInvTrade1Grid);
		InvTblsGetInvRect(7, gnResolution, &sgtTradeHisRect);
		InvTblsGetGrid(7, gnResolution, &sgtTrade2Cells);
		InvTblsGetInvRect(8, gnResolution, &sgtBankFrameInfo);
		InvTblsGetGrid(8, gnResolution, &sgtInvBankGrid);
		InvTblsGetInvRect(12, gnResolution, &sgtInvBigBankRect);
		InvTblsGetGrid(12, gnResolution, &sgtBigBankSlots);
		InvTblsGetInvRect(9, gnResolution, &sgtInvCubeRectTxt);
		InvTblsGetGrid(9, gnResolution, &sgtHoradricCubeGridTxt);
		InvTblsGetInvRect(10, gnResolution, &sgtInvGuildBoundsTxt);
		InvTblsGetGrid(10, gnResolution, &sgtGuildGridInfo);
		InvTblsGetInvRect(11, gnResolution, &sgtInvTrophyFrame);
		InvTblsGetGrid(11, gnResolution, &sgtTrophyLayout);
		sgfInvRowsCopied = TRUE;
	}
	if (!sgfInvNpcRowsCopied && sgInventoryMode && UINPCMenuGetActiveId(&dwId))
	{
		ptUnit = UnitGetFromId(dwId, 1);
		if (ptUnit != NULL)
		{
			dwRecord = UnitGetInvRecordIndex(ptUnit, 0, GameIsExpansion());
			InvTblsGetInvRect(dwRecord, gnResolution, &sgtNpcBox);
			InvTblsGetGrid(dwRecord, gnResolution, &sgtStoreSlotsInfo);
			sgfInvNpcRowsCopied = TRUE;
		}
	}
}

static void UIInvDrawPlace(INVENTORY *hInventory, INVGRIDTXT *ptGrid, int nRecord, BYTE bPage, UNIT *ptCursor)
{
	UNIT *ptFound;
	UNIT *ptOther;
	int nCount;
	BYTE bWidth;
	BYTE bHeight;

	if (bPage == 255)
	{
#line 1050
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ptOther = NULL;
	if (!sgdwInvPlace)
		return;
	ITEMSGetItemDimensions(ptCursor, &bWidth, &bHeight);
	if (sgnInvPlaceX < 0 || sgnInvPlaceY < 0)
		return;
	if (sgInventoryMode == 1 && (int)CursorGetX() < gnScreenWidth / 2)
		return;
	if ((int)CursorGetY() >= gnScreenHeight - 39)
		return;
	if (sgInventoryMode == 19 && (int)CursorGetX() < gnScreenWidth / 2)
		return;
	if ((int)CursorGetY() >= gnScreenHeight - 39)
		return;
	if (INVENTORYTestPlaceAt(hInventory, ptCursor, sgnInvPlaceX, sgnInvPlaceY, nRecord, &ptFound, &nCount, bPage))
	{
		UIInvDrawGridBoxes(ptGrid, (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY, bWidth, bHeight, 1);
		return;
	}
	if (INVENTORYTestSwapAt(hInventory, ptCursor, sgnInvPlaceX, sgnInvPlaceY, nRecord, &ptOther, bPage, TRUE) || ptOther != NULL && ((ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(ptOther)))->code == INV_CODE_BOX)
	{
		BYTE bOtherWidth;
		BYTE bOtherHeight;

		ITEMSGetItemDimensions(ptOther, &bOtherWidth, &bOtherHeight);
		UIInvDrawGridBoxes(ptGrid, ClientUnitGetX(ptOther), ClientUnitGetY(ptOther), bOtherWidth, bOtherHeight, 3);
		return;
	}
	UIInvDrawGridBoxes(ptGrid, (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY, bWidth, bHeight, 0);
}

struct INVSOCKETPOS
{
	int nX;
	int nY;
};

static const INVSOCKETPOS sgatInvSocketPos[6][2][4][6] =
{
	{
		{
			{ { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 2, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 1, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 3 }, { 1, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 1, 1 }, { 3, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 1 }, { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 2, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 2, 6 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 1, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 1, 4 }, { 1, 6 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 3, 1 }, { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 1 }, { 2, 3 }, { 2, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 2, 4 }, { 2, 6 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 1, 5 }, { 1, 7 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 3, 3 }, { 1, 3 }, { 3, 1 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 3, 4 }, { 1, 4 }, { 3, 2 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 1 }, { 2, 3 }, { 2, 5 }, { 2, 7 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 3 }, { 1, 1 }, { 3, 5 }, { 1, 5 }, { 3, 1 }, { 0, 0 } },
			{ { 2, 4 }, { 1, 2 }, { 3, 6 }, { 1, 6 }, { 3, 2 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 1, 5 }, { 3, 1 }, { 3, 3 }, { 3, 5 } },
			{ { 1, 2 }, { 1, 4 }, { 1, 6 }, { 3, 2 }, { 3, 4 }, { 3, 6 } },
		},
	},
};

static void __fastcall UIInvDrawSockets(UNIT *ptItem, INVGRIDTXT *ptGrid, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	const INVSOCKETPOS *ptPos;
	UNIT *ptGem;
	UNIT *hSocket;
	DWORD i;
	BYTE bWidth;
	BYTE bHeight;
	int nPosX;
	int nPosY;

#line 1118
	if (!ITEMSDataTestFlags(ptItem, 16))
		return;
	INVENTORY *hInventory = ptItem->ptInventory;
	hSocket = INVENTORYGetCategoryListHead(hInventory);
	ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
	ptPos = sgatInvSocketPos[ITEMSCurGemSockets(ptItem) - 1][bWidth - 1][bHeight - 1];
	for (i = 0; i < ITEMSCurGemSockets(ptItem); i++)
	{
		nPosX = (ptPos[i].nX - 1) * ptGrid->BoxWidth / 2 + nX;
		nPosY = (ptPos[i].nY + 1) * ptGrid->BoxHeight / 2 + nY;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPanelGemSocket;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, nPosX - 1, nPosY, -1, 0, 0);
		if (hSocket != NULL)
		{
			ptGem = (UNIT *)INVENTORYNodeGetKeyA(hSocket);
			GfxItemDrawInPanel(ptGem, nPosX, nPosY - ptGrid->BoxHeight);
			hSocket = INVENTORYNodeGetNext(hSocket);
		}
	}
}

static __inline BOOL UIInvTestQuestItemDone(ITEMSTXT *ptItemStats)
{
	if (ptItemStats->quest)
	{
		if (ptItemStats->code == 544437089)
		{
			if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 9, 5))
				return TRUE;
		}
		else if (ptItemStats->code == 544897400)
		{
			if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 20, 5))
				return TRUE;
		}
		else if (ptItemStats->code == 540177012)
		{
			if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 37, 8) || StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 37, 7))
				return TRUE;
		}
	}
	return FALSE;
}

static void __fastcall UIInvDrawGridItems(UNIT *ptUnit)
{
	INVGRIDTXT *ptGrid;
	UNIT *ptPlayer;
	UNIT *ptItem;
	INVENTORY *hInventory;
	UNIT *hNode;
	int nRecord;
	int nX;
	int nY;
	UNIT *ptCursor;
	BYTE bWidth;
	BYTE bHeight;

	UIInvCopyInventoryRows();
	ptPlayer = UnitGetPlayer();
	switch (UnitGetType(ptUnit))
	{
	case 0:
		switch (sgbInvPage)
		{
		case 1:
			ptGrid = &sgtInvTrade1Grid;
			break;
		case 2:
			ptGrid = &sgtTrade2Cells;
			break;
		case 4:
			if (GameIsExpansion())
				ptGrid = &sgtBigBankSlots;
			else
				ptGrid = &sgtInvBankGrid;
			break;
		case 3:
			ptGrid = &sgtHoradricCubeGridTxt;
			break;
		default:
			ptGrid = &sgtPlayerCells;
			break;
		}
		break;
	case 1:
		ptGrid = &sgtStoreSlotsInfo;
		break;
	default:
		return;
	}
	hInventory = ptUnit->ptInventory;
	if (hInventory == NULL)
		return;
	nRecord = UnitGetInvRecordIndex(ptUnit, sgbInvPage, GameIsExpansion());
	hNode = INVENTORYGetCategoryListHead(hInventory);
	while (hNode != NULL)
	{
		ptItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
		if (ptItem == NULL || INVENTORYNodeGetCategory(hNode) != 1)
			goto NextNode;
		nX = (int)ClientUnitGetX(ptItem);
		nY = (int)ClientUnitGetY(ptItem);
		ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
		if (ITEMSDataGetPage(ptItem) != sgbInvPage)
		{
			hNode = INVENTORYNodeGetNext(hNode);
			continue;
		}
		if (ptItem == sghSelItem && sgdwInvPlace)
		{
			if (CursorGetState() == 8 && !ITEMSTestTypeTransmogrify(sghSelItem))
				UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 0);
			else
				UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 1);
			GfxItemDrawInPanel(ptItem, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
#line 1306
			if (!ITEMSGetTypeHasInv(ptItem) || ITEMSGetTypeGemSockets(ptItem) <= 0 || !ITEMSDataTestFlags(ptItem, 2048))
				goto NextNode;
			UIInvDrawSockets(ptItem, ptGrid, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
		}
		else
		{
#line 1339
			if (ITEMSTestFitsInventorySpace(ptItem, ptPlayer, 0, 0, 0, 0) && !ITEMSDataTestFlags(ptItem, 4) && !ItemTestStatListOrPlayerState(ptItem) && ITEMSTestEffectsActive(ptItem))
			{
#line 1343
				if (!ITEMSDataTestFlags(ptItem, 16))
					UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 4);
				else
				{
					ITEMSTXT *ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(ptItem));
					int nColor = 2;

					if (UIInvTestQuestItemDone(ptItemStats))
						nColor = 0;
					UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, nColor);
				}
			}
			else
				UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 0);
			GfxItemDrawInPanel(ptItem, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
		}
NextNode:
		hNode = INVENTORYNodeGetNext(hNode);
	}
	if (UnitGetType(ptUnit) == 1)
		return;
	ptCursor = (UNIT *)INVENTORYGetCursorItem(ptPlayer->ptInventory);
	if (ptCursor == NULL)
		return;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	switch (sgInventoryMode)
	{
	case 11:
		if (sgbInvPage == 1)
			return;
		if (sgbInvPage == 2)
		{
			if (nX <= sgtTrade2Cells.Left || nX >= sgtTrade2Cells.Right || nY < sgtTrade2Cells.Top || nY > sgtTrade2Cells.Bottom)
				return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 12:
	case 13:
		if (sgbInvPage == 4)
		{
			if (GameIsExpansion())
			{
				if (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom)
					break;
				return;
			}
			if (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)
				break;
			return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 14:
		if (sgbInvPage == 3)
		{
			if (nX < sgtHoradricCubeGridTxt.Left || nX >= sgtHoradricCubeGridTxt.Right || nY < sgtHoradricCubeGridTxt.Top || nY > sgtHoradricCubeGridTxt.Bottom)
				return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 16:
		break;
	}
	UIInvDrawPlace(hInventory, ptGrid, nRecord, sgbInvPage, ptCursor);
}

static void __fastcall UIInvDrawGridBoxes(INVGRIDTXT *ptGrid, int dwX, int dwY, BYTE bWidth, BYTE bHeight, int nColor)
{
	int dwPlaceX = 0;
	int dwPlaceY = 0;
	int x = 0, y;

	for (y = dwY; y < dwY + bHeight; y++)
	{
		for (x = dwX; x < dwX + bWidth; x++)
		{
			dwPlaceX = ptGrid->BoxWidth * x + ptGrid->Left;
			dwPlaceY = ptGrid->BoxHeight * y + ptGrid->Top;
			if (dwPlaceX >= 0 && dwPlaceX < gnViewWidth && dwPlaceY >= 0 && dwPlaceY < gnVisibleHeight)
				GfxDrawRect((int)dwPlaceX, (int)dwPlaceY, ptGrid->BoxWidth, ptGrid->BoxHeight, sgabInvDrawColors[nColor], 0);
		}
	}
}

static BOOL __fastcall UIInvTestSocketItem(UNIT *hItem, UNIT *hTarget)
{
	INVENTORY *hInventory;

	if (hItem == NULL || hTarget == NULL || sgInventoryMode == 10 || sgInventoryMode == 11)
		return FALSE;
	if (!ITEMSIsGem(hItem))
		return FALSE;
#line 1482
	if (!ITEMSDataTestFlags(hTarget, 2048))
		return FALSE;
	if (!ITEMSGetTypeHasInv(hTarget) || ITEMSGetTypeGemSockets(hTarget) <= 0)
		return FALSE;
#line 1488
	if (!ITEMSDataTestFlags(hTarget, 16))
		return FALSE;
	if (ITEMSDataTestFlags(hTarget, 256))
		return FALSE;
	hInventory = hTarget->ptInventory;
	if (hInventory == NULL)
		return FALSE;
	return ITEMSCurGemSockets(hTarget) > INVENTORYGetCategoryListCount(hInventory);
}

/* FIT: inline size: 8 copies below keep the casts of the old import macros; without them UIInvWriteQuantity is not expanded as in 1.10 */
static void __fastcall UIInvDrawDesc(UNIT *ptUnit, BOOL fHireling)
{
	const Unicode *pwszF9e;
	const Unicode *pwszText;
	UNIT *ptOwner;
	INVENTORY *hInventory;
	ITEMSTXT *ptItemStats;
	DWORD dwQuality;
	DWORD dwString;
	int nTextColor;
	int nLeft;
	int nBottom;
	int nX;
	int nY;
	int nNameColor;
	int nLevelColor;
	int nStrColor;
	int nDexColor;
	int nLevel;
	int nPercent;
	int nStrBonus;
	int nDexBonus;
	int nClass;
	int nWidth;
	int nHeight;

	nTextColor = 0;
	nNameColor = 0;
	nLevelColor = 0;
	nStrColor = 0;
	nDexColor = 0;
	Unicode wszText[1024];
	Unicode wszLines[1024];
	Unicode wszSuffix[256];
	Unicode wszGem[256];
	Unicode wszCharm[256];
	Unicode wszRunes[256];
	Unicode wszDurability[256];
	Unicode wszLevel[256];
	Unicode wszStr[256];
	Unicode wszDex[256];
	Unicode wszDamage[256];
	Unicode wszBlock[256];
	Unicode wszSmite[256];
	Unicode wszDefense[256];
	Unicode wszUnid[256];
	Unicode wszClass[256];
	int nClassColor = 0;
	Unicode wszFlag[256];
	Unicode wszQuantity[256];
	Unicode wszSpeed[1024];
	Unicode wszName[1024];
	Unicode wszMods[4096];
	pwszF9e = StrGetStringByIndex(3998);
	Unicode wszUnused[10];
	ptOwner = ptUnit;
	if (fHireling && UnitGetPlayer() != NULL)
		ptOwner = UnitGetPlayer();
	if (!UIPanelTestBeltHasUpperRows())
	{
		if (UIGetState(36))
		{
			nBottom = gnScreenHeight + gnUiPanelY - 63;
			nLeft = gnUiPanelX + 272;
			nX = (int)CursorGetX();
			nY = (int)CursorGetY();
			if (nX >= nLeft && nX <= nLeft + 32 && nY >= nBottom - 32 && nY <= nBottom)
				D2WinFontSetHoverText(StrGetStringByIndex(4144), gnUiPanelX + 287, gnUiPanelY + gnScreenHeight - 98, 0, 1);
		}
		if (UIGetState(1) || UIGetState(23) || UIGetState(25) || UIGetState(12) || UIGetState(14) || UIGetState(26))
		{
			nBottom = gnUiPanelY + gnScreenHeight - 64;
			nLeft = gnScreenWidth - gnUiPanelX - 302;
			nX = (int)CursorGetX();
			nY = (int)CursorGetY();
			if (nX >= nLeft && nX <= nLeft + 32 && nY >= nBottom - 32 && nY <= nBottom)
				D2WinFontSetHoverText(StrGetStringByIndex(4144), gnScreenWidth - gnUiPanelX - 287, gnUiPanelY + gnScreenHeight - 99, 0, 1);
			{
				nBottom = gnScreenHeight + gnUiPanelY - 69;
				nLeft = gnScreenWidth - gnUiPanelX - 237;
				nX = (int)CursorGetX();
				nY = (int)CursorGetY();
				if (nX >= nLeft && nX <= nLeft + 20 && nY >= nBottom - 18 && nY <= nBottom && !UINPCMenuTestDialogUp())
				{
					dwString = 4125;
					switch (sgInventoryMode)
					{
					case 1:
						dwString = 4099;
						break;
					case 12:
					case 13:
					case 15:
						dwString = 4126;
						break;
					case 11:
						dwString = 4129;
						break;
					}
					D2WinFontSetHoverText(StrGetStringByIndex(dwString), gnScreenWidth - gnUiPanelX - 222, gnScreenHeight + gnUiPanelY - 89, 0, 1);
				}
			}
			UIInvDrawWeaponTabHint();
		}
	}
	if ((sgdwInv1013db6c || sgdwInvPlace) && sghSelItem != NULL && ptUnit->ptInventory != NULL && INVENTORYGetCursorItem(ptUnit->ptInventory) == NULL)
	{
	hInventory = ptUnit->ptInventory;
	if (!UIGetState(23) && hInventory != NULL && sghSelItem != NULL && !INVENTORYTestHasItem(hInventory, sghSelItem))
		return;
	if (sgdwInvPlace && !sgdwInv100fabe4 && UINPCMenuIsGamble() && (int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		UIInvWriteItemName(sghSelItem, wszName, 128);
		Unicode::strcpy(wszUnid, StrGetStringByIndex(3455));
		Unicode::strcat(wszUnid, pwszF9e);
		Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(wszUnid));
		switch (ITEMSGetType(sghSelItem))
		{
		case 60:
		case 85:
		case 86:
		case 87:
			Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(StrGetStringByIndex(10917)));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 61:
		case 71:
			Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(StrGetStringByIndex(10921)));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 62:
		case 69:
			Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(StrGetStringByIndex(10919)));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 63:
		case 70:
			Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(StrGetStringByIndex(10920)));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 64:
		case 68:
			Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(StrGetStringByIndex(10918)));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 65:
		case 67:
		case 88:
			Unicode::strcat((Unicode *)(DWORD)wszText, (const Unicode *)(DWORD)(StrGetStringByIndex(10923)));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 66:
		case 72:
		case 73:
			Unicode::strcat(wszText, StrGetStringByIndex(10922));
			Unicode::strcat(wszText, pwszF9e);
			break;
		}
		Unicode::strcat(wszText, wszName);
		UIPrependColorCode(wszText, 0);
		UIInvWriteNamePrice(wszText, wszLines);
		D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
		if (sgnInvTextY - nHeight > 0)
			D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, nTextColor, 1);
		else
			D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, nTextColor, 1);
		return;
	}
	dwQuality = ITEMSDataGetModType(sghSelItem);
	if (CursorGetState() == 8 || ITEMSTestTypeTransmogrify(sghSelItem))
	{
		UIInvDrawTransmuteDesc();
		return;
	}
	if (dwQuality == 5)
	{
#line 3994
		if (ITEMSDataTestFlags(sghSelItem, 16))
		{
			UIInvDrawItemDesc(ptUnit);
			return;
		}
	}
	if (ITEMSGetType(sghSelItem) == ITEMTYPE_BOOK)
	{
		UIInvDrawBookDesc();
		return;
	}
	nClass = ITEMSGetClassSpecific(sghSelItem);
	if (nClass != 7)
	{
		Unicode::strcat(wszClass, StrGetStringByIndex((WORD)(nClass + 10917)));
		Unicode::strcat(wszClass, pwszF9e);
		if (UnitGetClass(ptOwner) != nClass)
			nClassColor = 1;
	}
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(sghSelItem));
#line 4029
	D2ASSERT(ptItemStats);
	if (ITEMSGetQuiver(sghSelItem))
		UIInvWriteQuantityName(sghSelItem, wszText, ptItemStats);
	else
		UIInvWriteDurability(sghSelItem, wszDurability, ptItemStats);
	{
		BOOL fStrOk;
		BOOL fDexOk;
		BOOL fLevelOk;

		ITEMSTestFitsInventorySpace(sghSelItem, ptOwner, 0, &fStrOk, &fDexOk, &fLevelOk);
#line 4049
		if (ITEMSDataTestFlags(sghSelItem, 16))
		{
			nLevel = ITEMSGetRequiredLevel(sghSelItem, ptOwner);
			if (nLevel > 1)
			{
				if (!fLevelOk)
					nLevelColor = 1;
				UIInvWriteRequiredLevel(wszLevel, nLevel);
			}
		}
		if (ITEMSIsA(sghSelItem, ITEMTYPE_SOCKETFILLER_TYPE))
			UIInvWriteGemEffect(wszGem);
		if (ITEMSGetTypeHasInv(sghSelItem))
			if (sghSelItem->ptInventory != NULL)
				UIInvWriteRunes(sghSelItem->ptInventory, wszRunes);
		if (ITEMSIsA(sghSelItem, 13))
			UIInvWriteCharm(wszCharm);
		if (ITEMSIsA(sghSelItem, 45) || ITEMSIsA(sghSelItem, 50))
		{
			UIInvWriteSocketed(sghSelItem, wszFlag);
			nStrBonus = 0;
			nDexBonus = 0;
			nPercent = (int)StatsGetTotalValue(sghSelItem, 91, 0);
			if (nPercent)
			{
				nStrBonus = UIInvCalcPercent(ptItemStats->reqstr, nPercent, 100);
				nDexBonus = UIInvCalcPercent(ptItemStats->reqdex, nPercent, 100);
			}
#line 4085
			if (ITEMSDataTestFlags(sghSelItem, 4194304))
			{
				nStrBonus -= 10;
				nDexBonus -= 10;
			}
			if (ptItemStats->reqdex > 0)
			{
				if (!fDexOk)
					nDexColor = 1;
				UIInvWriteRequiredDexterity(wszDex, ptItemStats, nDexBonus);
			}
			if (ptItemStats->reqstr > 0)
			{
				if (!fStrOk)
					nStrColor = 1;
				UIInvWriteRequiredStrength(wszStr, ptItemStats, nStrBonus);
			}
			if (ITEMSIsA(sghSelItem, 45))
			{
				if (StatsUnitCalcMinDamage(sghSelItem, FALSE) >= 0)
					if (StatsUnitCalcMaxDamage(sghSelItem, FALSE) >= 0)
						UIInvWriteDamage(sghSelItem, wszDamage, ptItemStats);
				UIInvWriteAttackSpeed(sghSelItem, wszSpeed, ptItemStats);
			}
			if (ITEMSIsA(sghSelItem, 51))
			{
				if (ptOwner != NULL && UnitGetClass(ptOwner) == 3 && (!ITEMSIsClassSpecific(sghSelItem) || ITEMSGetClassSpecific(sghSelItem) == 3))
					UIInvWriteSmiteDamage(sghSelItem, wszSmite, ptItemStats);
				UIInvWriteBlockChance(sghSelItem, wszBlock, ptItemStats);
			}
			else if (ITEMSIsA(sghSelItem, 15) && ptOwner != NULL && UnitGetClass(ptOwner) == 6)
				UIInvWriteSmiteDamage(sghSelItem, wszSmite, ptItemStats);
			if (ITEMSIsA(sghSelItem, 50))
				if (StatsUnitCalcArmorClass(sghSelItem) > 0)
					UIInvWriteDefense(ptOwner, sghSelItem, wszDefense, ptItemStats);
		}
		switch (dwQuality)
		{
		case 7:
			nNameColor = 4;
			break;
		case 4:
			nNameColor = 3;
			break;
		case 6:
			nNameColor = 9;
			break;
		case 8:
			nNameColor = 8;
			break;
		case 9:
			nNameColor = 10;
			break;
		case 5:
			nNameColor = 2;
			break;
		default:
#line 4171
			if (ITEMSDataTestFlags(sghSelItem, 2048))
				nNameColor = 5;
#line 4175
			else if (ITEMSDataTestFlags(sghSelItem, 4194304))
				nNameColor = 5;
		}
#line 4184
		if (!ITEMSDataTestFlags(sghSelItem, 16) && (int)1 <= sgInventoryMode && (int)sgInventoryMode <= 9 && !sgdwInv100fabe4)
			nNameColor = 0;
#line 4196
		if (ITEMSDataTestFlags(sghSelItem, 16))
		{
#line 4199
			if (!ITEMSDataTestFlags(sghSelItem, 2048))
				UIInvWriteQuantity(sghSelItem, wszQuantity, ptItemStats);
			UIModsWriteItemStatLines(sghSelItem, wszMods, 4096, TRUE, NULL);
		}
		else
		{
			pwszText = StrGetStringByIndex(3455);
			Unicode::strcpy(wszUnid, pwszText);
			Unicode::strcat(wszUnid, pwszF9e);
		}
		UIInvWriteSpellLine(sghSelItem, wszQuantity, ptItemStats);
		UIInvWriteItemName(sghSelItem, wszName, 256);
		Unicode::strcpy(wszText, UIPrependColorCode(wszFlag, 3));
		Unicode::strcat(wszText, UIPrependColorCode(wszMods, 3));
		Unicode::strcat(wszText, UIPrependColorCode(wszUnid, 1));
		Unicode::strcat(wszText, UIPrependColorCode(wszSpeed, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszLevel, nLevelColor));
		Unicode::strcat(wszText, UIPrependColorCode(wszStr, nStrColor));
		Unicode::strcat(wszText, UIPrependColorCode(wszDex, nDexColor));
		Unicode::strcat(wszText, UIPrependColorCode(wszClass, nClassColor));
		Unicode::strcat(wszText, UIPrependColorCode(wszDurability, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszGem, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszCharm, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszQuantity, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszDamage, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszSmite, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszBlock, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszDefense, 0));
		Unicode::strcat(wszText, UIPrependColorCode(wszRunes, 4));
#line 4239
		if (ITEMSDataTestFlags(sghSelItem, 256))
			nNameColor = 1;
		Unicode::strcat(wszText, UIPrependColorCode(wszName, nNameColor));
	}
	if (!sgInventoryMode)
		Unicode::strcpy(wszLines, wszText);
	else if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice(wszText, wszLines);
	else
		Unicode::strcpy(wszLines, wszText);
	if (ptItemStats->quest && ptItemStats->code != 543647084)
	{
		if (!sgInventoryMode && (sghSelItem == NULL || !sghSelItem->dwMode))	/* FIT: inline size: nested and not `&&`, 1 unit or more */
		{
			if (ptItemStats->code == 543452002)
			{
				Unicode::strcpy(wszText, wszLines);
				Unicode::strcpy(wszLines, StrGetStringByIndex(2205));
				Unicode::strcat(wszLines, pwszF9e);
				Unicode::strcat(wszLines, wszText);
			}
			else if (ptItemStats->code == 544763746)
			{
				Unicode::strcpy(wszText, wszLines);
				Unicode::strcpy(wszLines, StrGetStringByIndex(2204));
				Unicode::strcat(wszLines, pwszF9e);
				Unicode::strcat(wszLines, wszText);
			}
		}
		nTextColor = 4;
		UIPrependColorCode(wszLines, nTextColor);
	}
	UIIdentity((DWORD)wszLines);
	if (Unicode::strlen(wszLines) >= 1023u)
		(wszLines)[1023] = 0;
	D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, nTextColor, 1);
	else
		D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, nTextColor, 1);
	}
}
#define INV_BANK_BUTTON_X (!GameIsExpansion() ? gnUiPanelX + 275 : gnUiPanelX + 272)
#define INV_BANK_BUTTON_Y (!GameIsExpansion() ? gnScreenHeight + gnUiPanelY - 65 : gnScreenHeight + gnUiPanelY - 64)

#define INV_DRAW_QUARTERS(tContext) \
	do { \
		(tContext).dwFrame = 0; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0); \
		(tContext).dwFrame = 1; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0); \
		(tContext).dwFrame = 2; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0); \
		(tContext).dwFrame = 3; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0); \
	} while (0)

#define INV_BOX_LOC(ptLoc, bColor) \
	do { \
		INVBODYLOCTXT *ptBox = (ptLoc); \
		int dwBoxLeft = ptBox->Left; \
		int dwBoxTop = ptBox->Top; \
		if (dwBoxLeft >= 0 && dwBoxLeft < gnViewWidth && dwBoxTop >= 0 && dwBoxTop < gnVisibleHeight) \
			GfxDrawRect(dwBoxLeft, dwBoxTop, ptBox->Width, ptBox->Height, (bColor), 0); \
	} while (0)

#define INV_DRAW_EMPTY(tContext, dwInventory, nLoc, nPic, nFrame, nPos) \
	do { \
		if (INVENTORYGetLocSlot(dwInventory, nLoc) == NULL) \
		{ \
			(tContext).hCelFile = sgahInvPics[nPic]; \
			(tContext).dwFrame = (nFrame); \
			D2GfxScaleDrawCel(&(tContext), sgatInvBodyLocs[nLoc].Left + sgatInvBodyPicPos[nPos].nX, \
				sgatInvBodyLocs[nLoc].Bottom + sgatInvBodyPicPos[nPos].nY, -1, 5, 0); \
		} \
	} while (0)

static void UIInvRefreshNpcPage(void)
{
	DWORD dwNpcId;

	if (GetTickCount() > sgdwInv1013db8c)
		sgdwInv1013db8c = 0;
	if (sgdwInv1013db94 == 1 && !sgdwInv1013db8c && UINPCMenuGetActiveId(&dwNpcId))
	{
		UIInvSelectNPCTradePage(sgbInvPage);
		sgdwInv1013db94 = 0;
	}
}

static void UIInvDrawNpcTrade(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwNpcId;
	DWORD dwFont;
	const Unicode *pwszText;
	INVTAB *ptTab;
	UNIT *ptUnit;
	INVENTORY *hInventory;
	int nWidth;
	int nColor;
	int i;
	int k;

	if (sgdwInv1013db70 == 1)
	{
		for (i = 0; i < 4; i++)
			sgatInvTabs[i].dwPressed = 0;
		sgInventoryMode = 1;
		hInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		sgdwInv1013db70 = 0;
	}
	for (k = 0; k < 18; k++)
		((DWORD *)&tCelContext)[k] = 0;
	tCelContext.hCelFile = sghNpcMenu1013dfcc;
	tCelContext.dwDirection = 0;
	INV_DRAW_QUARTERS(tCelContext);
	if (UINPCMenuGetActiveId(&dwNpcId))
	{
		ptUnit = UnitGetFromId(dwNpcId, 1);
		if (ptUnit != NULL)
			UIInvDrawGridItems(ptUnit);
	}
	tCelContext.hCelFile = UILoadBuySellFile();
	for (i = 0; i < sgnInvPageTabs; i++)
	{
		tCelContext.dwFrame = sgatInvTabs[i].dwPressed + sgatInvTabs[i].wFrame;
		D2GfxScaleDrawCel(&tCelContext, sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX - 1, gnScreenHeight + gnUiPanelY - 63, -1, 5, 0);
	}
	dwFont = D2WinFontSet(1);
	for (i = 0, ptTab = sgatInvTab; i < sgnInvTabs; i++, ptTab++)
	{
		nColor = 0;
		if (ptTab->dwSelected)
			nColor = 4;
		if (!ptTab->dwEnabled)
			continue;
		pwszText = StrGetStringByIndex(ptTab->wString);
		nWidth = D2WinFontGetTextWidth(pwszText);
		tCelContext.hCelFile = sghInv1013dbac;
		if (nColor == 4)
			tCelContext.dwFrame = (DWORD)i;
		else if (nColor == 0)
			tCelContext.dwFrame = (DWORD)(i + 4);
		D2GfxScaleDrawCel(&tCelContext, 80 * i + gnUiPanelX, gnScreenHeight + gnUiPanelY - 449, -1, 5, 0);
		if (!UINPCMenuIsGamble())
			D2WinFontDrawText(pwszText, ptTab->nX - nWidth / 2 + gnUiPanelX, ptTab->nY + gnScreenHeight + gnUiPanelY - 480, nColor, 0);
	}
	D2WinFontSet(dwFont);
}

static void UIInvDrawCursorPlace(INVENTORY *hInventory)
{
	UNIT *ptCursorItem;
	BYTE bCursorWidth;
	BYTE bCursorHeight;

	if ((sgInventoryMode != 1 || (int)CursorGetX() >= gnScreenWidth / 2) && (int)CursorGetY() < gnScreenHeight - 39)
	{
		if ((int)CursorGetX() < gnScreenWidth / 2)
		{
			sgdwInvBodyLoc = 0;
			return;
		}
		ptCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
		if (ptCursorItem != NULL && sgdwInv1013db6c)
		{
			ITEMSGetItemDimensions(ptCursorItem, &bCursorWidth, &bCursorHeight);
			if (ITEMSTestTypeBodyLocEqual(ptCursorItem, sgdwInvBodyLoc) && ITEMSTestFitsInventorySpace(ptCursorItem, UnitGetPlayer(), 0, 0, 0, 0))
			{
				INV_BOX_LOC(&sgatInvBodyLocs[sgdwInvBodyLoc], sgabInvDrawColors[1]);
			}
			else if (UIInvTestSocketItem(ptCursorItem, (UNIT *)INVENTORYGetLocSlot(hInventory, sgdwInvBodyLoc)))
			{
				INV_BOX_LOC(&sgatInvBodyLocs[sgdwInvBodyLoc], sgabInvDrawColors[1]);
			}
			else
			{
				INV_BOX_LOC(&sgatInvBodyLocs[sgdwInvBodyLoc], sgabInvDrawColors[0]);
			}
		}
	}
}

static __inline void UIInvDrawEquippedItem(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc, int nOffsetX, int nOffsetY)
{
	UNIT *ptItem;
	UNIT *ptOther;
	BOOL fTwoHanded;
	int nX;
	int nY;
	BYTE bWidth;
	BYTE bHeight;

	ptOther = NULL;
	ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
	if (ptItem == NULL)
		return;
	ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
	fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, hInventory) == 2;
	switch (nLoc)
	{
	case 4:
		ptOther = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
		if (fTwoHanded && !ITEMSGetQuiver(ptOther) && !ITEMSGetQuiver(ptItem))
		{
			GfxItemDrawInPanel(ptItem, ((sgatInvBodyLocs[4].Width - bWidth * sgtPlayerCells.BoxWidth) >> 1) + nOffsetX + sgatInvBodyLocs[5].Left, ((sgatInvBodyLocs[4].Height - bHeight * sgtPlayerCells.BoxHeight) >> 1) + nOffsetY + sgatInvBodyLocs[5].Top);
			INV_BOX_LOC(&sgatInvBodyLocs[5], sgabInvDrawColors[0]);
		}
		break;
	case 5:
		ptOther = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
		if (fTwoHanded && !ITEMSGetQuiver(ptOther) && !ITEMSGetQuiver(ptItem))
		{
			GfxItemDrawInPanel(ptItem, ((sgatInvBodyLocs[5].Width - bWidth * sgtPlayerCells.BoxWidth) >> 1) + nOffsetX + sgatInvBodyLocs[4].Left, ((sgatInvBodyLocs[5].Height - bHeight * sgtPlayerCells.BoxHeight) >> 1) + nOffsetY + sgatInvBodyLocs[4].Top);
			INV_BOX_LOC(&sgatInvBodyLocs[4], sgabInvDrawColors[0]);
		}
		break;
	}
	nX = ((sgatInvBodyLocs[nLoc].Width - bWidth * sgtPlayerCells.BoxWidth) >> 1) + sgatInvBodyLocs[nLoc].Left;
	nY = ((sgatInvBodyLocs[nLoc].Height - bHeight * sgtPlayerCells.BoxHeight) >> 1) + sgatInvBodyLocs[nLoc].Top;
	switch (nLoc)
	{
	case 8:
		nX += 2;
		nY -= 2;
		break;
	case 2:
	case 6:
	case 7:
	case 10:
		nY -= 2;
		break;
	case 3:
		nX += 3;
		break;
	case 9:
		nX += 2;
		nY -= 4;
		break;
	case 4:
	case 5:
		nX += nOffsetX;
		nY += nOffsetY;
		break;
	}
	if (ptItem == sghSelItem && sgdwInv1013db6c)
	{
		if (CursorGetState() == 8)
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[0]);
		else
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[1]);
		GfxItemDrawInPanel(ptItem, nX, nY);
#line 1649
		if (!ITEMSGetTypeHasInv(ptItem) || ITEMSGetTypeGemSockets(ptItem) <= 0 || !ITEMSDataTestFlags(ptItem, 2048))
			return;
		UIInvDrawSockets(ptItem, &sgtPlayerCells, nX, nY);
		return;
	}
	if (ptOther == NULL && (ITEMSGetShoots(ptItem) || ITEMSGetQuiver(ptItem)))
		INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[0]);
	else if (ITEMSTestFitsInventorySpace(ptItem, ptPlayer, 0, 0, 0, 0) && !ItemTestStatListOrPlayerState(ptItem) && ITEMSTestEffectsActive(ptItem))
	{
#line 1664
		if (!ITEMSDataTestFlags(ptItem, 16))
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[4]);
	}
	else
		INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[0]);
	GfxItemDrawInPanel(ptItem, nX, nY);
}

static void UIInvDrawEquipped(void)
{
	UNIT *ptPlayer;
	INVENTORY *hInventory;
	int nLoc;
	int nOffsetX = 0;
	int nOffsetY = 0;

	if (GameIsExpansion() && sgnInvWeaponTab)
	{
		nOffsetX = 4;
		nOffsetY = -4;
	}
	ptPlayer = UnitGetPlayer();
	hInventory = ptPlayer->ptInventory;
	UnitGetInvRecordIndex(ptPlayer, 0, GameIsExpansion());
	UIInvCopyInventoryRows();
	for (nLoc = 0; nLoc < 11; nLoc++)
		UIInvDrawEquippedItem(ptPlayer, hInventory, nLoc, nOffsetX, nOffsetY);
	UIInvDrawCursorPlace(hInventory);
}

static void UIInvDrawTabHint(void)
{
	UNIT *ptPlayer;
	UNIT *ptNpc;
	int i;

	if (sgnInvPointX >= sgtNpcBox.Left && sgnInvPointX <= sgtNpcBox.Right && sgnInv1013db10 >= gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 <= sgtNpcBox.Bottom)
	{
		for (i = 0; i < sgnInvPageTabs; i++)
		{
			if (sgatInvTabs[i].dwEnabled == 1 && sgnInvPointX > sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX && sgnInvPointX < sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX + 45 && sgnInv1013db10 > gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 < gnScreenHeight + gnUiPanelY - 65)
			{
				if (sgatInvTabs[i].wString == 10095)
				{
					Unicode wszPrice[256];

					ptPlayer = UnitGetPlayer();
					ptNpc = UINPCMenuGetActive();
					if (ptPlayer != NULL && ptNpc != NULL)
					{
						Unicode::sprintf(256, wszPrice, StrGetStringByIndex(10095), ITEMSGetAllRepairCosts(0, ptPlayer, UnitGetClass(ptNpc), GameGetDifficulty(), UINPCMenuGetFirstQuestRecord(), 0));
						D2WinFontSetHoverText(wszPrice, sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX, gnScreenHeight + gnUiPanelY - 100, 0, 0);
					}
				}
				else
					D2WinFontSetHoverText(StrGetStringByIndex(sgatInvTabs[i].wString), sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX, gnScreenHeight + gnUiPanelY - 100, 0, 0);
				break;
			}
		}
	}
}

static void UIInvDrawTradeNames(void)
{
	char szTradeGold[15];
	const char *pszName;
	UNIT *ptUnit;
	Unicode *pwc;
	int nLen;

	D2WinFontSet(1);
	Unicode wszMyName[23];
	ptUnit = UnitGetPlayer();
	if (ptUnit != NULL)
	{
		pszName = RosterGetPlayerName(ptUnit);
		if (pszName != NULL)
			Unicode::win2Unicode(wszMyName, pszName, 23);
	}
	Unicode wszTradeName[23];
	Unicode::strcpy(wszTradeName, UITradeGetPartnerName());
	nLen = Unicode::strlen(wszTradeName);
	if (D2WinFontGetTextWidth(wszTradeName) > 112)
	{
		pwc = &wszTradeName[nLen];
		do
		{
			*pwc = 0;
			pwc--;
		} while (D2WinFontGetTextWidth(wszTradeName) > 112);
	}
	D2WinFontDrawText(wszTradeName, gnUiPanelX + 25, 27 - gnUiPanelY, 0, 0);
	Unicode::strcpy(wszTradeName, wszMyName);
	nLen = Unicode::strlen(wszTradeName);
	if (D2WinFontGetTextWidth(wszTradeName) > 112)
	{
		pwc = &wszTradeName[nLen];
		do
		{
			*pwc = 0;
			pwc--;
		} while (D2WinFontGetTextWidth(wszTradeName) > 112);
	}
	D2WinFontDrawText(wszTradeName, gnUiPanelX + 25, 242 - gnUiPanelY, 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(2215), gnUiPanelX - D2WinFontGetTextWidth(StrGetStringByIndex(2215)) / 2 + 187, 27 - gnUiPanelY, 0, 0);
	Unicode wszTradeGold[15];
	SStrPrintf(szTradeGold, 15, "%d", UITradeGetPartnerGold());
	Unicode::win2Unicode(wszTradeGold, szTradeGold, 15);
	D2WinFontDrawText(wszTradeGold, gnUiPanelX - D2WinFontGetTextWidth(wszTradeGold) + 292, 27 - gnUiPanelY, 0, 0);
	D2WinFontDrawText(StrGetStringByIndex(2215), gnUiPanelX - D2WinFontGetTextWidth(StrGetStringByIndex(2215)) / 2 + 187, 242 - gnUiPanelY, 0, 0);
	SStrPrintf(szTradeGold, 15, "%d", UITradeGetOwnGold());
	Unicode::win2Unicode(wszTradeGold, szTradeGold, 15);
	D2WinFontDrawText(wszTradeGold, gnUiPanelX - D2WinFontGetTextWidth(wszTradeGold) + 292, 242 - gnUiPanelY, 0, 0);
}

void __fastcall UIInvDrawPanel(void)
{
	D2CELCONTEXT tPanelContext;
	UNIT *ptPlayer;
	UNIT *ptUnit;
	UNIT *ptItem;
	UNIT *ptOther;
	INVENTORY *hInventory;
	BOOL fTwoHanded;
	int nCursorX;
	int nCursorY;
	int nOffsetX;
	int nOffsetY;
	BOOL fNpc;
	int k;
	DWORD dwFrame;
	BYTE bPage;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (sgInventoryMode == 10)
		return;
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		UIInvRefreshNpcPage();
		UIInvDrawNpcTrade();
		UIInvDrawGoldButton(2);
	}
	for (k = 0; k < 18; k++)
		((DWORD *)&tPanelContext)[k] = 0;
	tPanelContext.dwDirection = 0;
	switch (sgInventoryMode)
	{
	case 12:
	case 13:
	{
		DWORD dwLimit;
		BYTE bPage;
		int nX;
		int nY;
		const Unicode *pwszText;

		if (sghInv1013dbb4 != NULL)
		{
			if (GameIsExpansion())
				tPanelContext.hCelFile = sghInvBankTabs;
			else
				tPanelContext.hCelFile = sghInv1013dbb4;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		dwLimit = UnitCalcGoldBankLimit(UnitGetPlayer());
		{
			Unicode wszGold[100];

			Unicode::sprintf(100, wszGold, StrGetStringByIndex(4051), dwLimit);
			if (GameIsExpansion())
				D2WinFontDrawText(wszGold, gnUiPanelX + 78, gnScreenHeight + gnUiPanelY - 415, 0, 0);
			else
				D2WinFontDrawText(wszGold, gnUiPanelX + 78, gnScreenHeight + gnUiPanelY - 219, 0, 0);
		}
		bPage = sgbInvPage;
		sgbInvPage = 4;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = bPage;
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcd0 + 10;
		D2GfxScaleDrawCel(&tPanelContext, INV_BANK_BUTTON_X, INV_BANK_BUTTON_Y, -1, 5, 0);
		UIInvDrawGoldButton(0);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= INV_BANK_BUTTON_X && nX <= INV_BANK_BUTTON_X + 40 && nY >= INV_BANK_BUTTON_Y - 35 && nY <= INV_BANK_BUTTON_Y + 5)
		{
			pwszText = StrGetStringByIndex(4144);
			D2WinFontSetHoverText(pwszText, INV_BANK_BUTTON_X - D2WinFontGetTextWidth(pwszText) / 2 + 12, INV_BANK_BUTTON_Y - 35, 0, 0);
		}
		break;
	}
	case 14:
	{
		BYTE bPage;
		BOOL fRunning;
		DWORD dwTick;
		const Unicode *pwszText;

		if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		{
			UIChangeState(26, 1, 0);
			MsgSendCommandThreeWords(79, 23, 0, 0);
			return;
		}
		if (sghInv1013dbb8 != NULL)
		{
			tPanelContext.hCelFile = sghInv1013dbb8;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		bPage = sgbInvPage;
		if (!sgdwInv1013db98 || sgdwInv1013db9c >= 14)
		{
			sgbInvPage = 3;
			UIInvDrawGridItems(UnitGetPlayer());
			sgbInvPage = bPage;
		}
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcd8 + 10;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 65, -1, 5, 0);
		tPanelContext.hCelFile = sghInv1013dbb0;
		tPanelContext.dwFrame = sgdwInv1013dce0;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 144, gnScreenHeight + gnUiPanelY - 188, -1, 5, 0);
		if (sgdwInv1013db98)
		{
			fRunning = TRUE;
			dwTick = GetTickCount();
			if (dwTick - sgdwInv1013dba0 > 70)
			{
				sgdwInv1013dba0 = dwTick;
				sgdwInv1013db9c++;
				if (sgdwInv1013db9c >= 30)
				{
					sgdwInv1013db98 = 0;
					if (sghInv1013dba4 != NULL)
					{
						ArchiveFreeCel(sghInv1013dba4);
						sghInv1013dba4 = NULL;
					}
					fRunning = FALSE;
				}
			}
			if (fRunning)
			{
				tPanelContext.hCelFile = sghInv1013dba4;
				tPanelContext.dwFrame = sgdwInv1013db9c;
				D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth / 2, gnScreenHeight / 2 - 1, -1, 3, 0);
			}
		}
		D2WinFontSet(1);
		if (nCursorX > gnUiPanelX + 275 && nCursorX < gnUiPanelX + 315 && nCursorY > gnScreenHeight + gnUiPanelY - 100 && nCursorY < gnScreenHeight + gnUiPanelY - 60)
		{
			pwszText = StrGetStringByIndex(4144);
			D2WinFontSetHoverText(pwszText, gnUiPanelX - D2WinFontGetTextWidth(pwszText) / 2 + 289, gnScreenHeight + gnUiPanelY - 100, 0, 0);
		}
		else if (nCursorX > gnUiPanelX + 144 && nCursorX < gnUiPanelX + 184 && nCursorY > gnScreenHeight + gnUiPanelY - 223 && nCursorY < gnScreenHeight + gnUiPanelY - 183)
		{
			pwszText = StrGetStringByIndex(3341);
			D2WinFontSetHoverText(pwszText, gnUiPanelX - D2WinFontGetTextWidth(pwszText) / 2 + 158, gnScreenHeight + gnUiPanelY - 223, 0, 0);
		}
		break;
	}
	}
	tPanelContext.hCelFile = sghPanelInvChar;
	tPanelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 320, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
	tPanelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 64, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
	tPanelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 320, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
	tPanelContext.dwFrame = 7;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 64, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
	UIInvCopyInventoryRows();
	if (sgnInvWeaponTab && FogIsExpansion() && GameIsExpansion())
	{
		tPanelContext.hCelFile = sghInvWeaponTab;
		tPanelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyLocs[5].Left + sgatInvBodyPicPos[11].nX, sgatInvBodyLocs[5].Bottom + sgatInvBodyPicPos[11].nY, -1, 5, 0);
		tPanelContext.hCelFile = sghInvWeaponTab;
		tPanelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyLocs[4].Left + sgatInvBodyPicPos[10].nX, sgatInvBodyLocs[4].Bottom + sgatInvBodyPicPos[10].nY, -1, 5, 0);
	}
	ptPlayer = UnitGetPlayer();
	hInventory = ptPlayer->ptInventory;
	INV_DRAW_EMPTY(tPanelContext, hInventory, 3, 0, 0, 0);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 8, 1, 0, 1);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 9, 2, 0, 2);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 1, 3, 1, 3);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 10, 3, 0, 4);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 2, 4, 0, 5);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 6, 4, 1, 7);
	INV_DRAW_EMPTY(tPanelContext, hInventory, 7, 4, 1, 6);
	nOffsetX = 0;
	nOffsetY = 0;
	if (GameIsExpansion() && sgnInvWeaponTab)
	{
		nOffsetX = 4;
		nOffsetY = -4;
	}
	ptOther = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, hInventory) == 2;
	if (INVENTORYGetLocSlot(hInventory, 5) == NULL)
	{
		tPanelContext.hCelFile = sgahInvPics[5];
		tPanelContext.dwFrame = 0;
		if (ptOther != NULL)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left + nOffsetX, sgatInvBodyPicPos[9].nY + nOffsetY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left + nOffsetX, sgatInvBodyPicPos[9].nY + nOffsetY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
	}
	if (INVENTORYGetLocSlot(hInventory, 4) == NULL)
	{
		tPanelContext.hCelFile = sgahInvPics[5];
		tPanelContext.dwFrame = 0;
		if (ptItem != NULL)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left + nOffsetX, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom + nOffsetY, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left + nOffsetX, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom + nOffsetY, -1, 5, 0);
	}
	tPanelContext.hCelFile = sgahInvPics[5];
	tPanelContext.dwFrame = 0;
	if (ptOther != NULL && ptItem != NULL)
	{
		if (!fTwoHanded)
		{
			if (INVENTORYGetLocSlot(hInventory, 5) == NULL)
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left, sgatInvBodyPicPos[9].nY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
			if (INVENTORYGetLocSlot(hInventory, 4) == NULL)
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom, -1, 5, 0);
		}
	}
	else if (ptOther == NULL && ptItem != NULL)
	{
		if (INVENTORYGetLocSlot(hInventory, 5) == NULL)
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left, sgatInvBodyPicPos[9].nY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
	}
	else if (ptOther != NULL && ptItem == NULL)
	{
		if (INVENTORYGetLocSlot(hInventory, 4) == NULL)
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom, -1, 5, 0);
	}
	if (sgInventoryMode == 11 && sghInv6fbf69fc != NULL)
	{
		tPanelContext.hCelFile = sghInv6fbf69fc;
		INV_DRAW_QUARTERS(tPanelContext);
		tPanelContext.hCelFile = UILoadBuySellFile();
		if (sgdwInv1013dcb0)
		{
			tPanelContext.dwFrame = 17;
			D2GfxScaleDrawCelPalette(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 278, -1, 5, 2);
		}
		else
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 278, -1, 5, 0);
		}
		if (sgdwInvTradeHold)
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCelPalette(&tPanelContext, gnUiPanelX + 223, gnScreenHeight + gnUiPanelY - 64, -1, 5, 1);
		}
		else if (!sgdwInv1013dcac && !sgdwInv1013dcb4)
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 223, gnScreenHeight + gnUiPanelY - 64, -1, 5, 0);
		}
		else
		{
			tPanelContext.dwFrame = 17;
			D2GfxScaleDrawCelPalette(&tPanelContext, gnUiPanelX + 223, gnScreenHeight + gnUiPanelY - 64, -1, 5, 2);
		}
		dwFrame = 10;
		if (sgdwInv1013dcb8 == 1)
			dwFrame = 11;
		tPanelContext.dwFrame = dwFrame;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 64, -1, 5, 0);
		bPage = sgbInvPage;
		sgbInvPage = 1;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = 2;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = bPage;
		UIInvDrawTradeNames();
	}
	bPage = sgbInvPage;
	sgbInvPage = 0;
	UIInvDrawGridItems(UnitGetPlayer());
	sgbInvPage = bPage;
	UIInvDrawEquipped();
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvDrawTabHint();
	UIInvDrawGoldButton(1);
	tPanelContext.hCelFile = UILoadBuySellFile();
	tPanelContext.dwFrame = (sgdwInv1013dd1c != 0) + 10;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 302, gnScreenHeight + gnUiPanelY - 64, -1, 5, 0);
	ptUnit = UnitGetPlayer();
	fNpc = FALSE;
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9 && nCursorX < gnScreenWidth / 2)
	{
		DWORD dwNpcId;

		if (UINPCMenuGetActiveId(&dwNpcId))
		{
			ptItem = UnitGetFromId(dwNpcId, 1);
			if (ptItem != NULL)
			{
				ptUnit = ptItem;
				fNpc = TRUE;
			}
		}
	}
	UIInvDrawDesc(ptUnit, fNpc);
}

static void __fastcall UIInvWriteQuantityName(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	if (StatsUnitGetValue(ptItem, 70, 0) <= 0)
		return;
	Unicode::strcpy(pwszText, StrGetStringByIndex(3462));
	SStrPrintf(szNumber, 10, "%ld", StatsUnitGetValue(ptItem, 70, 0));
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
	Unicode::strcat(pwszText, StrGetStringByIndex(ptItemStats->namestr));
}

static void __fastcall UIInvWriteSocketed(UNIT *hItem, Unicode *pwszText)
{
	const Unicode *pwszSep;
	BOOL fEthereal = FALSE;

	Unicode wszPart[16];
	pwszSep = StrGetStringByIndex(3998);
	Unicode::win2Unicode(wszPart, "", 15);
	Unicode::strcpy(pwszText, wszPart);
#line 1727
	if (ITEMSDataTestFlags(hItem, 4194304))
	{
		Unicode::win2Unicode(wszPart, "Ethereal", 15);
		Unicode::strcat(pwszText, StrGetStringByIndex(22745));
		fEthereal = TRUE;
	}
#line 1735
	if (ITEMSDataTestFlags(hItem, 2048))
	{
		if (fEthereal)
		{
			Unicode::win2Unicode(wszPart, ", ", 15);
			Unicode::strcat(pwszText, wszPart);
		}
		Unicode::strcat(pwszText, StrGetStringByIndex(3453));
		Unicode wszNumber[10];
		char szNumber[10];
		const Unicode *pwszF9b;

		pwszF9b = StrGetStringByIndex(3995);
		SStrPrintf(szNumber, 10, "(%i)", ITEMSCurGemSockets(hItem));
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		Unicode::strcat(pwszText, pwszF9b);
		Unicode::strcat(pwszText, wszNumber);
		fEthereal = TRUE;
	}
	if (fEthereal)
		Unicode::strcat(pwszText, pwszSep);
}

static void __fastcall UIInvWriteDurability(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	BOOL fColored;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	if (!ITEMSTestTypeHasDurability(ptItem) || StatsUnitCalcMaxDurability(ptItem) <= 0 || ITEMSGetTypeThrowable(ptItem))
		return;
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 75, 0))
		fColored = TRUE;
	Unicode::strcpy(pwszText, StrGetStringByIndex(3457));
	SStrPrintf(szNumber, 10, "%i", StatsUnitGetValue(ptItem, 72, 0));
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, StrGetStringByIndex(3463));
	Unicode::strcat(pwszText, pwszF9b);
	SStrPrintf(szNumber, 10, "%i", StatsUnitCalcMaxDurability(ptItem));
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	if (fColored)
		UIPrependColorCode(wszNumber, 3);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteRequiredLevel(Unicode *pwszText, int nValue)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	Unicode::strcpy(pwszText, StrGetStringByIndex(3469));
	SStrPrintf(szNumber, 10, "%i", nValue);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteRequiredStrength(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	int nValue;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	nValue = ptItemStats->reqstr + nBonus;
	if (nValue <= 0)
	{
		pwszText->wUnit = 0;
		return;
	}
	Unicode::strcpy(pwszText, StrGetStringByIndex(3458));
	SStrPrintf(szNumber, 10, "%i", nValue);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteRequiredDexterity(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	int nValue;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	nValue = ptItemStats->reqdex + nBonus;
	if (nValue <= 0)
	{
		pwszText->wUnit = 0;
		return;
	}
	Unicode::strcpy(pwszText, StrGetStringByIndex(3459));
	SStrPrintf(szNumber, 10, "%i", nValue);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvCalcDamage(UNIT *ptUnit, UNIT *ptItem, int nStatMin, int nStatMax, int *pnMin, int *pnMax, BOOL *pfColored);
static void __fastcall UIInvWriteDamage(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[256];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	UNIT *ptPlayer;
	BOOL fColored;
	int nMax;
	int nMin;
	int nString;

	Unicode wszNumber[256];
	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	ptPlayer = UnitGetPlayer();
	if (ITEMSIsA(ptItem, 38))
	{
		int nMissile = ITEMSGetTypeMissileType(ptItem);
		Unicode wszThrow[256];
		int nColor = 0;
		int nSeconds;

		nMin = MissileCalcEMin(NULL, ptPlayer, nMissile, 1);
		nMax = MissileCalcEMax(NULL, ptPlayer, nMissile, 1);
		Unicode::strcpy(wszThrow, StrGetStringByIndex(3467));
		UIPrependColorCode(wszThrow, 0);
		switch (MissileGetElemType(nMissile))
		{
		case 5:
			nColor = 2;
			nSeconds = MissileGetELevLen(NULL, ptPlayer, nMissile, 1) / 25;
			if (nSeconds <= 0)
				nSeconds = 1;
			nMin /= nSeconds;
			nMax /= nSeconds;
			break;
		case 4:
			nColor = 3;
			break;
		case 1:
			nColor = 1;
			break;
		case 2:
			nColor = 4;
			break;
		}
		nMin += MissileCalcMinDamage(NULL, ptPlayer, nMissile, 1);
		nMax += MissileCalcMaxDamage(NULL, ptPlayer, nMissile, 1);
		nMin >>= 8;
		nMax >>= 8;
		if (nMax <= nMin)
			nMax = nMin;
		SStrPrintf(szNumber, 256, "%i", nMin);
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		UIPrependColorCode(wszNumber, nColor);
		Unicode::strcat(wszThrow, pwszF9b);
		Unicode::strcat(wszThrow, wszNumber);
		if (nMin != nMax)
		{
			Unicode::strcat(wszThrow, pwszF9b);
			Unicode::strcat(wszThrow, StrGetStringByIndex(3464));
			SStrPrintf(szNumber, 256, "%i", nMax);
			Unicode::win2Unicode(wszNumber, szNumber, 9);
			UIPrependColorCode(wszNumber, nColor);
			Unicode::strcat(wszThrow, pwszF9b);
			Unicode::strcat(wszThrow, wszNumber);
		}
		Unicode::strcat(wszThrow, pwszF9e);
		Unicode::strcpy(pwszText, wszThrow);
		return;
	}
	fColored = FALSE;
	if (ITEMSTestOneOrTwoHanded(ptPlayer, ptItem))
	{
		UIInvCalcDamage(ptPlayer, ptItem, 23, 24, &nMin, &nMax, &fColored);
		Unicode wszTwoHanded[128];
		Unicode::strcpy(wszTwoHanded, StrGetStringByIndex(3466));
		Unicode::strcat(wszTwoHanded, pwszF9b);
		SStrPrintf(szNumber, 256, "%i", nMin);
		Unicode::win2Unicode(wszNumber, szNumber, 5);
		if (fColored)
			UIPrependColorCode(wszNumber, 3);
		Unicode::strcat(wszTwoHanded, wszNumber);
		Unicode::strcat(wszTwoHanded, pwszF9b);
		Unicode::strcat(wszTwoHanded, StrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		Unicode::win2Unicode(wszNumber, szNumber, 5);
		Unicode::strcat(wszTwoHanded, pwszF9b);
		Unicode::strcat(wszTwoHanded, wszNumber);
		Unicode::strcat(wszTwoHanded, pwszF9e);
		UIInvCalcDamage(ptPlayer, ptItem, 21, 22, &nMin, &nMax, &fColored);
		Unicode wszOneHanded[128];
		Unicode::strcpy(wszOneHanded, StrGetStringByIndex(3465));
		Unicode::strcat(wszOneHanded, pwszF9b);
		SStrPrintf(szNumber, 256, "%i", nMin);
		Unicode::win2Unicode(wszNumber, szNumber, 5);
		if (fColored)
			UIPrependColorCode(wszNumber, 3);
		Unicode::strcat(wszOneHanded, wszNumber);
		Unicode::strcat(wszOneHanded, pwszF9b);
		Unicode::strcat(wszOneHanded, StrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		Unicode::win2Unicode(wszNumber, szNumber, 5);
		Unicode::strcat(wszOneHanded, pwszF9b);
		Unicode::strcat(wszOneHanded, wszNumber);
		Unicode::strcat(wszOneHanded, pwszF9e);
		UIPrependColorCode(wszTwoHanded, 0);
		UIPrependColorCode(wszOneHanded, 0);
		Unicode::strcpy(pwszText, wszTwoHanded);
		Unicode::strcat(pwszText, wszOneHanded);
	}
	else
	{
		if (ITEMSGetTypeTwoHanded(ptItem))
		{
			UIInvCalcDamage(ptPlayer, ptItem, 23, 24, &nMin, &nMax, &fColored);
			nString = 3466;
		}
		else
		{
			UIInvCalcDamage(ptPlayer, ptItem, 21, 22, &nMin, &nMax, &fColored);
			nString = 3465;
		}
		nMax = nMax > nMin + 1 ? nMax : nMin + 1;
		Unicode::strcpy(pwszText, StrGetStringByIndex((WORD)nString));
		SStrPrintf(szNumber, 256, "%i", nMin);
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		Unicode::strcat(pwszText, pwszF9b);
		if (fColored)
			UIPrependColorCode(wszNumber, 3);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, pwszF9b);
		Unicode::strcat(pwszText, StrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		Unicode::strcat(pwszText, pwszF9b);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, pwszF9e);
	}
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 18, 0) || StatsUnitGetBonusValue(ptItem, 17, 0) || StatsUnitGetBonusValue(ptItem, 159, 0) || StatsUnitGetBonusValue(ptItem, 160, 0))
		fColored = TRUE;
	if (ITEMSGetTypeThrowable(ptItem))
	{
		Unicode wszThrow[256];
		Unicode::strcpy(wszThrow, StrGetStringByIndex(3467));
		UIPrependColorCode(wszThrow, 0);
		UIInvCalcDamage(ptPlayer, ptItem, 159, 160, &nMin, &nMax, &fColored);
		SStrPrintf(szNumber, 256, "%i", nMin);
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		UIPrependColorCode(wszNumber, fColored ? 3 : 0);
		Unicode::strcat(wszThrow, pwszF9b);
		Unicode::strcat(wszThrow, wszNumber);
		Unicode::strcat(wszThrow, pwszF9b);
		Unicode::strcat(wszThrow, StrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		UIPrependColorCode(wszNumber, fColored ? 3 : 0);
		Unicode::strcat(wszThrow, pwszF9b);
		Unicode::strcat(wszThrow, wszNumber);
		Unicode::strcat(wszThrow, pwszF9e);
		Unicode::strcat(pwszText, wszThrow);
	}
}

static void __fastcall UIInvCalcDamage(UNIT *ptUnit, UNIT *ptItem, int nStatMin, int nStatMax, int *pnMin, int *pnMax, BOOL *pfColored)
{
	UNIT *ptWearer;
	BOOL fWorn;
	int nActive;
	int nMin;
	int nMax;
	int nBaseMin;
	int nBaseMax;
	int nValue;
	int nPeriod;
	struct ACT *ptAct;
	int nBonus;

	*pnMin = 1;
	*pnMax = 2;
	if (ptUnit == NULL || ptItem == NULL)
		return;
	nActive = 0;
	ptWearer = (UNIT *)StatsTestModifying(sghSelItem, &nActive);
	fWorn = ptWearer != NULL;
	if (ptWearer != NULL && ptWearer != ptUnit)
		ptUnit = ptWearer;
	StatsUnitApplyDye(ptUnit, ptItem, 1);
	nMin = StatsUnitGetValue(ptItem, nStatMin, 0);
	nMax = StatsUnitGetValue(ptItem, nStatMax, 0);
	if (!fWorn)
		StatsUnitRemoveDye(ptUnit, ptItem);
	else
		StatsUnitApplyDye(ptUnit, ptItem, nActive);
	nBaseMin = StatsUnitGetBaseValue(ptItem, nStatMin, 0);
	nBaseMax = StatsUnitGetBaseValue(ptItem, nStatMax, 0);
	if (nBaseMin < nMin || nBaseMax < nMax)
		*pfColored = TRUE;
	if (nMax <= nMin)
		nMax = nMin;
	nValue = StatsUnitGetValue(ptItem, 272, 0);
	if (nValue && DataTblsGetItemStatCost(272) != NULL && (ptAct = ptUnit->ptAct) != NULL)
	{
		int nTime = 0;
		nPeriod = EnvGetCycleValue(ptAct, &nTime);
		nBonus = ITEMSUnpackByTime(nValue, nPeriod, nTime, NULL, NULL, NULL);
		nMax += nBonus;
		if (nBonus)
			*pfColored = TRUE;
	}
	nValue = StatsUnitGetValue(ptItem, 273, 0);
	if (nValue && DataTblsGetItemStatCost(273) != NULL && (ptAct = ptUnit->ptAct) != NULL)
	{
		int nTime = 0;
		nPeriod = EnvGetCycleValue(ptAct, &nTime);
		nBonus = ITEMSUnpackByTime(nValue, nPeriod, nTime, NULL, NULL, NULL);
		nMax += UIInvCalcPercent(nMax, nBonus, 100);
		if (nBonus)
			*pfColored = TRUE;
	}
	*pnMin = nMin;
	*pnMax = nMax;
}

static void __fastcall UIInvWriteBlockChance(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[32];
	UNIT *ptPlayer;
	SKILL *hSkill;
	int nBlock;
	int nLevel;

	nBlock = StatsUnitGetValue(ptItem, 20, 0);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer != NULL)
	{
		nBlock += ((CHARSTATSTXT *)DataTblsGetCharStats(ptPlayer->dwClassId))->BlockFactor;
		hSkill = SkillsFindByKeyAnyItem(ptPlayer, 117);
		if (hSkill != NULL && StatsGetState(ptPlayer, 101))
		{
			nLevel = SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
			nBlock += SkillsCalcCurveParamFive(nLevel, SKILL_HOLY_SHIELD);
		}
		if (nBlock > 75)
			nBlock = 75;
	}
	if (!nBlock)
		return;
	Unicode wszNumber[32];
	Unicode wszText[256];
	SStrPrintf(szNumber, 32, "%d%%\n", nBlock);
	Unicode::win2Unicode(wszNumber, szNumber, 32);
	if (nBlock > ptItemStats->block)
		UIPrependColorCode(wszNumber, 3);
	Unicode::strcpy(wszText, StrGetStringByIndex(11018));
	UIPrependColorCode(wszText, 0);
	Unicode::strcpy(pwszText, wszText);
	Unicode::strcat(pwszText, wszNumber);
}

static void __fastcall UIInvWriteSmiteDamage(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	UNIT *ptControl;
	SKILL *hSkill;
	DWORD dwLevel;
	int nMin;
	int nMax;
	int nString;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	nMin = ptItemStats->mindam;
	nMax = ptItemStats->maxdam;
	if (ITEMSIsA(ptItem, 51))
	{
		nString = 3468;
		ptControl = UnitGetPlayer();
		hSkill = SkillsFindByKeyAnyItem(ptControl, 117);
		if (hSkill != NULL && StatsGetState(ptControl, 101))
		{
			dwLevel = SkillsCalcNodeLevel(ptControl, hSkill, 1);
			nMin += SkillsCalcValueA(ptControl, SKILL_HOLY_SHIELD, dwLevel, 1) >> 8;
			nMax += SkillsCalcValueB(ptControl, SKILL_HOLY_SHIELD, dwLevel, 1) >> 8;
		}
	}
	else if (ITEMSIsA(ptItem, 15))
		nString = 21782;
	else
		return;
	Unicode::strcpy(pwszText, StrGetStringByIndex((WORD)nString));
	SStrPrintf(szNumber, 10, "%i", nMin);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, StrGetStringByIndex(3464));
	SStrPrintf(szNumber, 10, "%i", nMax);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteDefense(UNIT *ptUnit, UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	UNIT *ptWearer;
	BOOL fWorn;
	BOOL fColored;
	int nActive;
	int nDefense;
	int nValue;
	int nPeriod;
	struct ACT *ptAct;
	int nBonus;

	if (ptUnit == NULL)
		return;
	Unicode wszNumber[10];
	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	nActive = 0;
	ptWearer = (UNIT *)StatsTestModifying(sghSelItem, &nActive);
	fWorn = ptWearer != NULL;
	if (ptWearer != NULL && ptUnit != ptWearer)
		ptUnit = ptWearer;
	StatsUnitApplyDye(ptUnit, sghSelItem, 1);
	nDefense = StatsUnitCalcArmorClass(sghSelItem);
	if (!fWorn)
		StatsUnitRemoveDye(ptUnit, sghSelItem);
	else
		StatsUnitApplyDye(ptWearer, sghSelItem, nActive);
	fColored = FALSE;
	if (StatsUnitGetBaseValue(ptItem, 31, 0) != nDefense)
		fColored = TRUE;
	nValue = StatsUnitGetValue(ptItem, 268, 0);
	if (nValue && DataTblsGetItemStatCost(268) != NULL && (ptAct = ptUnit->ptAct) != NULL)
	{
		int nTime = 0;
		nPeriod = EnvGetCycleValue(ptAct, &nTime);
		nBonus = ITEMSUnpackByTime(nValue, nPeriod, nTime, NULL, NULL, NULL);
		nDefense += nBonus;
		if (nBonus)
			fColored = TRUE;
	}
	nValue = StatsUnitGetValue(ptItem, 269, 0);
	if (nValue && DataTblsGetItemStatCost(269) != NULL && (ptAct = ptUnit->ptAct) != NULL)
	{
		int nTime = 0;
		nPeriod = EnvGetCycleValue(ptAct, &nTime);
		nBonus = ITEMSUnpackByTime(nValue, nPeriod, nTime, NULL, NULL, NULL);
		nDefense += UIInvCalcPercent(nDefense, nBonus, 100);
		if (nBonus)
			fColored = TRUE;
	}
	Unicode::strcpy(pwszText, StrGetStringByIndex(3461));
	Unicode::strcat(pwszText, pwszF9b);
	SStrPrintf(szNumber, 10, "%i", nDefense);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	if (fColored)
		UIPrependColorCode(wszNumber, 3);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteQuantity(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	if (StatsUnitGetValue(ptItem, 70, 0) <= 0 && (int)ITEMSGetTypeMaxStack(ptItem) <= 0)
		return;
	Unicode::strcpy(pwszText, StrGetStringByIndex(3462));
	SStrPrintf(szNumber, 10, "%ld", StatsUnitGetValue(ptItem, 70, 0));
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static Unicode * __fastcall UIInvWriteAttackSpeed(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	const Unicode *pwszF9c;
	int nRate;
	BOOL fColored;
	int nColumn;
	UNIT *ptControl;
	BOOL fThrown;
	int nClass;

	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	pwszF9c = StrGetStringByIndex(3996);
	ptControl = UnitGetPlayer();
	nRate = ITEMSGetAttackFrames(ptControl, ptItem);
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 93, 0))
		fColored = TRUE;
	if (nRate >= 28)
		nColumn = 5;
	else if (nRate < 10)
		nColumn = 1;
	else
	{
		ptControl = UnitGetPlayer();
		fThrown = (ITEMSIsA(ptItem, 35) || ITEMSIsA(ptItem, 27)) ? 1 : 0;
		nColumn = sgaanInvSpeed[nRate - 10][sgaanInvSpeedColumn[UnitGetClass(ptControl)][fThrown]];
	}
	nClass = -1;
	for (int i = 0; i < 15; i++)
	{
		if (ITEMSIsA(ptItem, sgatInvWeaponClass[i].nType))
		{
			nClass = i;
			break;
		}
	}
	if (nClass >= 0)
	{
		Unicode::strcpy(pwszText, StrGetStringByIndex(sgatInvWeaponClass[nClass].wString));
		Unicode::strcat(pwszText, pwszF9b);
		Unicode::strcat(pwszText, pwszF9c);
		Unicode::strcat(pwszText, pwszF9b);
	}
	Unicode wszSpeed[256];
	Unicode::strcpy(wszSpeed, StrGetStringByIndex(sgatInvSpeedName[nColumn].wString));
	if (fColored)
		UIPrependColorCode(wszSpeed, 3);
	Unicode::strcat(pwszText, wszSpeed);
	return Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteSpellLine(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;
	UNIT *ptPlayer;
	int nValue;

	if (ptItem == NULL || ptItemStats == NULL || !ptItemStats->spelldesc)
		return;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL || ptItemStats->spelldescstr == 5382)
		return;
	pwszF9b = StrGetStringByIndex(3995);
	pwszF9e = StrGetStringByIndex(3998);
	switch (ptItemStats->spelldesc)
	{
	case 1:
		Unicode::strcpy(pwszText, StrGetStringByIndex(ptItemStats->spelldescstr));
		Unicode::strcat(pwszText, pwszF9e);
		break;
	case 2:
		{
			Unicode wszNumber[10];

			nValue = ITEMSCalcFormula(ptPlayer, ptItem, ptItemStats->calc[0]);
			switch (ptItemStats->stat[0])
			{
			case 6:
			case 74:
				nValue = ITEMSScaleValueByPlayerClass(ptPlayer, nValue);
				break;
			case 8:
			case 26:
				nValue = ITEMSScaleValueByPlayerClassAlt(ptPlayer, nValue);
				break;
			}
			Unicode::strcpy(pwszText, StrGetStringByIndex(ptItemStats->spelldescstr));
			SStrPrintf(szNumber, 10, "%ld", nValue);
			Unicode::win2Unicode(wszNumber, szNumber, 9);
			Unicode::strcat(pwszText, pwszF9b);
			Unicode::strcat(pwszText, wszNumber);
			Unicode::strcat(pwszText, pwszF9e);
		}
		break;
	case 3:
		{
			Unicode wszNumber[10];

			nValue = ITEMSCalcFormula(ptPlayer, ptItem, ptItemStats->calc[0]);
			Unicode::strcpy(pwszText, StrGetStringByIndex(ptItemStats->spelldescstr));
			SStrPrintf(szNumber, 10, "%ld", nValue);
			Unicode::win2Unicode(wszNumber, szNumber, 9);
			Unicode::strcat(pwszText, pwszF9b);
			Unicode::strcat(pwszText, wszNumber);
			Unicode::strcat(pwszText, pwszF9e);
		}
		break;
	case 4:
		{
			nValue = ITEMSCalcFormula(ptPlayer, ptItem, ptItemStats->calc[0]);
			Unicode wszLine[512];

			Unicode::sprintf(512, wszLine, StrGetStringByIndex(ptItemStats->spelldescstr), nValue);
			Unicode::strcat(pwszText, wszLine);
			Unicode::strcat(pwszText, pwszF9e);
		}
		break;
	}
}

static UNIT *__fastcall UIInvFindOwnedSetItem(INVENTORY *hInventory, int nSetItem)
{
	UNIT *hNode;
	DWORD dwStored;
	UNIT *ptOwned;
	SETITEMSTXT *ptSetItem;
	BYTE bPage;

	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode != NULL; hNode = INVENTORYNodeGetNext(hNode))
	{
		ptOwned = (UNIT *)INVENTORYNodeGetKeyA(hNode);
		if (ITEMSDataGetModType(ptOwned) != 5)
			continue;
		bPage = ITEMSDataGetPage(ptOwned);
		if (bPage != 0 && bPage != 3 && bPage != 4 && bPage != 255)
			continue;
		dwStored = INVENTORYNodeGetCategory(hNode);
		if (dwStored != 1 && dwStored != 3 && dwStored != 4)
			continue;
		ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(ptOwned));
		if (ptSetItem != NULL && ptSetItem->nIndex == nSetItem)
			return ptOwned;
	}
	return NULL;
}

static void __fastcall UIInvWriteNamePrice(const Unicode *pwszName, Unicode *pwszText)
{
	Unicode wszPrice[64] = { 0 };
	const Unicode *pwszF9e;
	DWORD dwPrice;

	pwszF9e = StrGetStringByIndex(3998);
	Unicode::strcpy(pwszText, pwszName);
#line 3271
	if (sgInventoryMode == 4 && ITEMSDataTestFlags(sghSelItem, 4194304))
	{
		Unicode wszEthereal[128];
		Unicode::strcpy(wszEthereal, StrGetStringByIndex(22746));
		Unicode::strcat(pwszText, pwszF9e);
		Unicode::strcat(pwszText, UIPrependColorCode(wszEthereal, 1));
	}
	if (UINPCMenuFormatItemPrice(sghSelItem, sgdwInv100fabe4, &dwPrice, wszPrice, 64))
	{
		if ((wszPrice)[0])
			Unicode::strcat(pwszText, pwszF9e);
		Unicode::strcat(pwszText, wszPrice);
	}
	else if (sgInventoryMode != 4)
	{
		Unicode wszNoSale[64];
		Unicode::strcpy(wszNoSale, StrGetStringByIndex(3333));
		Unicode::strcat(pwszText, pwszF9e);
		Unicode::strcat(pwszText, UIPrependColorCode(wszNoSale, 1));
	}
}

__inline int __fastcall UIInvCalcPercent(int nValue, int nPercent, int nDivisor)
{
	int nResult;

	if (nDivisor == 0)
		return 0;
	if (nValue > 1048576)
	{
		if (nDivisor > nValue >> 4)
		{
			__int64 nValue64 = nValue;
			__int64 nPercent64 = nPercent;
			__int64 nDivisor64 = nDivisor;

			nValue64 *= nPercent64;
			nValue64 /= nDivisor64;
			return (int)nValue64;
		}
		nResult = nValue / nDivisor;
		nResult *= nPercent;
		return nResult;
	}
	if (nPercent > 65536)
	{
		if (nDivisor > nPercent >> 4)
		{
			__int64 nValue64 = nValue;
			__int64 nPercent64 = nPercent;
			__int64 nDivisor64 = nDivisor;

			nValue64 *= nPercent64;
			nValue64 /= nDivisor64;
			return (int)nValue64;
		}
		nResult = nPercent / nDivisor;
		nResult *= nValue;
		return nResult;
	}
	nResult = nValue * nPercent;
	nResult /= nDivisor;
	return nResult;
}

__inline SETSTXT * __fastcall InvTblsGetSets(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSets)
		return NULL;
	return &sgptDataTables->ptSetsTxt[nRow];
}

__inline PTSETITEMSTXT DataTblsGetSetItems(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSetItems)
		return NULL;
	return &sgptDataTables->ptSetItemsTxt[nRow];
}

static void __fastcall UIInvWriteGemEffect(Unicode *pwszText)
{
	const Unicode *pwszF9e;

	pwszF9e = StrGetStringByIndex(3998);
#line 3137
	D2ASSERT(ITEMSIsA(sghSelItem, ITEMTYPE_SOCKETFILLER_TYPE));
	UIModsWriteGemEffectText(sghSelItem, pwszText, 512);
	Unicode::strcat(pwszText, StrGetStringByIndex(11080));
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvDrawBookDesc(void)
{
	Unicode wszText[1024];
	Unicode wszUnused[512];
	const Unicode *pwszF9e;
	ITEMSTXT *ptItemStats;
	int nWidth;
	int nHeight;

	pwszF9e = StrGetStringByIndex(3998);
#line 3308
	D2ASSERT(sghSelItem && ITEMSGetType(sghSelItem) == ITEMTYPE_BOOK);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(sghSelItem));
#line 3312
	D2ASSERT(ptItemStats);
	UIInvWriteQuantity(sghSelItem, wszText, ptItemStats);
	if (!sgInventoryMode)
	{
		Unicode::strcat(wszText, StrGetStringByIndex(2203));
		Unicode::strcat(wszText, pwszF9e);
		Unicode::strcat(wszText, StrGetStringByIndex(2206));
		Unicode::strcat(wszText, pwszF9e);
	}
	Unicode wszName[128];
	UIInvWriteItemName(sghSelItem, wszName, 128);
	UIIdentity((DWORD)wszName);
	Unicode::strcat(wszText, wszName);
	Unicode wszLines[1024];
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice(wszText, wszLines);
	else
		Unicode::strcpy(wszLines, wszText);
	UIIdentity((DWORD)wszLines);
	D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, 0, 0);
	else
		D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, 0, 0);
}

static void __fastcall UIInvDrawItemDesc(UNIT *ptUnit)
{
	const Unicode *pwszF9e;
	UNIT *ptOwner;
	UNIT *ptOwned;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetItem;
	SETSTXT *ptSet;
	INVENTORY *hInventory;
	BOOL fLevelOk;
	BOOL fStrOk;
	BOOL fDexOk;
	int nLevelColor;
	int nStrColor;
	int nDexColor;
	int nLevel;
	int nPercent;
	int nStrBonus;
	int nDexBonus;
	int nWidth;
	int nHeight;
	int nClass;
	int i;

	nLevelColor = 0;
	nStrColor = 0;
	nDexColor = 0;
	Unicode wszText[1024];
	Unicode wszFinal[2048];
	Unicode wszName[256];
	Unicode wszSetName[256];
	Unicode wszDurability[256];
	Unicode wszLevel[256];
	Unicode wszStr[256];
	Unicode wszDex[256];
	Unicode wszDamage[256];
	Unicode wszBlock[256];
	Unicode wszSmite[256];
	Unicode wszDefense[256];
	Unicode wszLines[1024];
	Unicode wszSpeed[256];
	Unicode wszSetItems[512];
	Unicode wszMods[1024];
	Unicode wszItemBonus[512];
	Unicode wszOwner[512];
	Unicode wszClass[256];
	int nClassColor = 0;
	pwszF9e = StrGetStringByIndex(3998);
	ptOwner = ptUnit;
	if (UnitGetType(ptUnit) == UNIT_MONSTER && !MonsterGetHirelingKind(ptUnit))
		ptOwner = UnitGetPlayer();
	hInventory = ptUnit->ptInventory;
	if (!sgdwInv1013db6c && !sgdwInvPlace || sghSelItem == NULL)
		return;
	if (INVENTORYGetCursorItem(hInventory) != NULL)
		return;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(sghSelItem));
#line 3409
	D2ASSERT(ptItemStats);
	ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(sghSelItem));
	if (ptSetItem == NULL)
		return;
	ptSet = InvTblsGetSets(ptSetItem->set);
	if (ptSet == NULL)
		return;
	Unicode::strcpy(wszSetName, StrGetStringByIndex(ptSet->name));
	Unicode::strcat(wszSetName, pwszF9e);
	ITEMSTestFitsInventorySpace(sghSelItem, ptOwner, 0, &fStrOk, &fDexOk, &fLevelOk);
	UIInvWriteDurability(sghSelItem, wszDurability, ptItemStats);
	nLevel = ITEMSGetRequiredLevel(sghSelItem, ptOwner);
	if (nLevel > 1)
	{
		if (!fLevelOk)
			nLevelColor = 1;
		UIInvWriteRequiredLevel(wszLevel, nLevel);
	}
	if (ITEMSIsA(sghSelItem, 45) || ITEMSIsA(sghSelItem, 50))
	{
		nStrBonus = 0;
		nDexBonus = 0;
		nPercent = (int)StatsGetTotalValue(sghSelItem, 91, 0);
		if (nPercent)
		{
			nStrBonus = UIInvCalcPercent(ptItemStats->reqstr, nPercent, 100);
			nDexBonus = UIInvCalcPercent(ptItemStats->reqdex, nPercent, 100);
		}
#line 3459
		if (ITEMSDataTestFlags(sghSelItem, 4194304))
		{
			nStrBonus -= 10;
			nDexBonus -= 10;
		}
		if (ptItemStats->reqstr > 0)
		{
			if (!fStrOk)
				nStrColor = 1;
			UIInvWriteRequiredStrength(wszStr, ptItemStats, nStrBonus);
		}
		if (ptItemStats->reqdex > 0)
		{
			if (!fDexOk)
				nDexColor = 1;
			UIInvWriteRequiredDexterity(wszDex, ptItemStats, nDexBonus);
		}
	}
	Unicode::strcpy(wszLines, UIPrependColorCode(wszLevel, nLevelColor));
	Unicode::strcat(wszLines, UIPrependColorCode(wszStr, nStrColor));
	Unicode::strcat(wszLines, UIPrependColorCode(wszDex, nDexColor));
	nClass = ITEMSGetClassSpecific(sghSelItem);
	if (nClass != 7)
	{
		Unicode::strcat(wszClass, StrGetStringByIndex((WORD)(nClass + 10917)));
		Unicode::strcat(wszClass, pwszF9e);
		if (ptOwner != NULL && UnitGetType(ptOwner) == UNIT_PLAYER && UnitGetClass(ptOwner) != nClass)
			nClassColor = 1;
		Unicode::strcat(wszLines, UIPrependColorCode(wszClass, nClassColor));
	}
	Unicode::strcat(wszLines, UIPrependColorCode(wszDurability, 0));
	if (ITEMSIsA(sghSelItem, 45))
	{
		UIInvWriteAttackSpeed(sghSelItem, wszSpeed, ptItemStats);
		UIPrependColorCode(wszSpeed, 0);
		Unicode::strcat(wszLines, wszSpeed);
		if (StatsUnitCalcMinDamage(sghSelItem, FALSE) >= 0)
			if (StatsUnitCalcMaxDamage(sghSelItem, FALSE) >= 0)
			{
				UIInvWriteDamage(sghSelItem, wszDamage, ptItemStats);
				UIPrependColorCode(wszDamage, 0);
				Unicode::strcat(wszLines, wszDamage);
			}
	}
	if (ITEMSIsA(sghSelItem, 51))
	{
		if (ptOwner != NULL && UnitGetType(ptOwner) == UNIT_PLAYER && UnitGetClass(ptOwner) == 3 && (!ITEMSIsClassSpecific(sghSelItem) || ITEMSGetClassSpecific(sghSelItem) == 3))
		{
			UIInvWriteSmiteDamage(sghSelItem, wszSmite, ptItemStats);
			UIPrependColorCode(wszSmite, 0);
			Unicode::strcat(wszLines, wszSmite);
		}
		UIInvWriteBlockChance(sghSelItem, wszBlock, ptItemStats);
		UIPrependColorCode(wszBlock, 0);
		Unicode::strcat(wszLines, wszBlock);
	}
	if (ITEMSIsA(sghSelItem, 50))
		if (StatsUnitCalcArmorClass(sghSelItem) > 0)
		{
			UIInvWriteDefense(ptOwner, sghSelItem, wszDefense, ptItemStats);
			UIPrependColorCode(wszDefense, 0);
			Unicode::strcat(wszLines, wszDefense);
		}
	UIInvWriteItemName(sghSelItem, wszName, 256);
#line 3542
	if (ITEMSDataTestFlags(sghSelItem, 256))
		UIPrependColorCode(wszName, 1);
	else
		UIPrependColorCode(wszName, 2);
	Unicode::strcat(wszLines, wszName);
	wszMods[0] = 0;
#line 3551
	if (ITEMSDataTestFlags(sghSelItem, 2048))
	{
		Unicode wszFlag[300];

		UIInvWriteSocketed(sghSelItem, wszFlag);
		Unicode::strcpy(wszMods, wszFlag);
	}
	UIModsWriteItemStatLines(sghSelItem, wszMods, 1024, TRUE, NULL);
	wszItemBonus[0] = 0;
	UIModsWriteSetItemLines(ptOwner, sghSelItem, wszItemBonus, 512);
	wszOwner[0] = 0;
	if (sghSelItem != NULL && sghSelItem->dwMode == 1)
		UIModsWriteSetBonusLines(ptOwner, sghSelItem, wszOwner, 512);
	for (i = 0; i < ptSet->nNumItems; i++)
	{
		ptSetItem = ptSet->aptItems[i];
		if (ptSetItem == NULL)
			break;
		ptOwned = UIInvFindOwnedSetItem(hInventory, ptSetItem->nIndex);
		if (ptSetItem->wNameString)
		{
			UIInvFormatText(wszText, StrGetStringByIndex(10089), StrGetStringByIndex(ptSetItem->wNameString), NULL);
			Unicode::strcat(wszText, pwszF9e);
		}
		if (ptOwned != NULL)
			UIPrependColorCode(wszText, 2);
		else
			UIPrependColorCode(wszText, 1);
		Unicode::strcat(wszSetItems, wszText);
	}
	Unicode::strcpy(wszText, UIPrependColorCode(wszSetItems, 2));
	Unicode::strcat(wszText, UIPrependColorCode(wszSetName, 4));
	if ((wszOwner)[0])
	{
		Unicode::strcat(wszText, pwszF9e);
		Unicode::strcat(wszText, UIPrependColorCode(wszOwner, 4));
	}
	Unicode::strcat(wszText, pwszF9e);
	if ((wszItemBonus)[0])
		Unicode::strcat(wszText, UIPrependColorCode(wszItemBonus, 2));
	Unicode::strcat(wszText, UIPrependColorCode(wszMods, 3));
	Unicode::strcat(wszText, wszLines);
	if (!sgInventoryMode)
		Unicode::strcpy(wszFinal, wszText);
	else if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		DWORD dwPrice;
		Unicode wszPrice[64];
		if (UINPCMenuFormatItemPrice(sghSelItem, sgdwInv100fabe4, &dwPrice, wszPrice, 64))
		{
			Unicode::strcpy(wszFinal, wszText);
			if ((wszPrice)[0])
				Unicode::strcat(wszFinal, pwszF9e);
			Unicode::strcat(wszFinal, wszPrice);
		}
		else
		{
			Unicode::strcpy(wszFinal, wszText);
			if (sgInventoryMode != 4)
			{
				Unicode wszNoSale[64];
				Unicode::strcpy(wszNoSale, StrGetStringByIndex(3333));
				Unicode::strcat(wszFinal, pwszF9e);
				Unicode::strcat(wszFinal, UIPrependColorCode(wszNoSale, 1));
			}
		}
	}
	else
		Unicode::strcpy(wszFinal, wszText);
	UIIdentity((DWORD)wszFinal);
	D2WinFontGetTextSize(wszFinal, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszFinal, sgnInvTextX, sgnInvTextY, 0, 1);
	else
		D2WinFontSetHoverText(wszFinal, sgnInvTextLowX, nHeight + sgnInvTextLowY, 0, 1);
}

BOOL __fastcall UIInvThrottleAction(void)
{
	if (!GameGetGameType() || GameGetGameType() == 1)
		return TRUE;
	if (UITradeUpdateGiveUpTimeout())
	{
		UITradeWithdrawAccept();
		return FALSE;
	}
	if (GetTickCount() - sgdwInv1013dae0 > 250) {
		sgdwInv1013dae0 = GetTickCount();
		return TRUE; }
	return FALSE;
}

BOOL __fastcall UIInvTestNotTradeScreen(void)
{
	return sgInventoryMode != 11;
}

static BOOL UIInvTestTakeState(void)
{
	switch (sgInventoryMode)
	{
	case 0: case 1: case 2: case 11: case 12: case 14: case 15: case 19:
		return TRUE;
	case 3: case 4: case 5: case 17:
		return FALSE;
	}
	return FALSE;
}

static BOOL __fastcall UIInvBodyLocOnRArm(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc)
{
	int nClass;
	UNIT *hCursorItem;
	UNIT *hLoc5;
	UNIT *hLoc4;
	UNIT *hPointer;
	BOOL bResult;

	bResult = FALSE;
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
	hLoc5 = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	hLoc4 = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		if (hPointer != NULL && hLoc4 != NULL && !ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(39, UnitGetId(hLoc4), UnitGetId(hPointer));
			ItemCreateStatList(hLoc4);
			bResult = TRUE;
		}
	}
	else if (CursorGetState() == 8 && hLoc4 != NULL && !ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
	{
		MsgSendCommandDword(76, UnitGetId(hLoc4));
		ItemCreateStatList(hLoc4);
		bResult = TRUE;
	}
	switch ((DWORD)INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 0))
	{
	case 0:
		if (hCursorItem != NULL)
		{
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1))
			{
				nClass = ITEMSGetClassSpecific(hCursorItem);
				if (nClass == 7 || nClass == UnitGetClass(ptPlayer))
				{
					UnitSndPlayPlayerEvent(ptPlayer, 20);
					return TRUE;
				}
			}
			UnitSndPlayPlayerEvent(ptPlayer, 19);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(26, UnitGetId(hCursorItem), 4);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 2:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(27, UnitGetId(hCursorItem), 4);
			ItemCreateStatList(hLoc5);
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
			sgdwInv1013db70 = bResult;
		}
		break;
	case 3:
		if (UIInvTestTakeState())
		{
			if (!ItemTestStatListOrPlayerState(hLoc4))
				if (UIInvThrottleAction())
				{
					MsgSendCommandWord(28, 4);
					ItemCreateStatList(hLoc4);
					bResult = TRUE;
					sgdwInv1013db70 = bResult;
				}
			return bResult;
		}
		if ((int)sgInventoryMode < 19 && hLoc4 != NULL && UINPCMenuStartTransaction(ptPlayer, hLoc4, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
		{
			sgInventoryMode = 5;
			CursorSetHeldItem(NULL);
		}
		break;
	case 4:
		if (sgInventoryMode == 4)
		{
			if (hLoc5 != NULL)
				if (UINPCMenuStartTransaction(ptPlayer, hLoc5, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
			break;
		}
		if (!ItemTestStatListOrPlayerState(hLoc5))
			if (UIInvThrottleAction())
			{
				MsgSendCommandWord(28, 5);
				ItemCreateStatList(hLoc5);
				bResult = TRUE;
				sgdwInv1013db70 = bResult;
			}
		break;
	case 5:
		if (!ItemTestStatListOrPlayerState(hLoc4))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(29, UnitGetId(hCursorItem), 4);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 7:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc4) && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(30, UnitGetId(hCursorItem), 4);
			ItemCreateStatList(hCursorItem);
			ItemCreateStatList(hLoc4);
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
		}
		break;
	case 6:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
		{
			MsgSendCommandTwoDwords(33, UnitGetId(hCursorItem), UnitGetId(hLoc4));
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
		}
		break;
	}
	return bResult;
}

static BOOL __fastcall UIInvBodyLocOnLArm(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc)
{
	int nClass;
	UNIT *hCursorItem;
	UNIT *hLoc5;
	UNIT *hLoc4;
	UNIT *hPointer;
	BOOL bResult;

	bResult = FALSE;
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
	hLoc5 = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	hLoc4 = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		if (hPointer != NULL && hLoc5 != NULL && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(39, UnitGetId(hLoc5), UnitGetId(hPointer));
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
		}
	}
	else if (CursorGetState() == 8 && hLoc5 != NULL && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
	{
		MsgSendCommandDword(76, UnitGetId(hLoc5));
		ItemCreateStatList(hLoc5);
		bResult = TRUE;
	}
	switch ((DWORD)INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 0))
	{
	case 0:
		if (hCursorItem != NULL)
		{
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1))
			{
				nClass = ITEMSGetClassSpecific(hCursorItem);
				if (nClass == 7 || nClass == UnitGetClass(ptPlayer))
				{
					UnitSndPlayPlayerEvent(ptPlayer, 20);
					return TRUE;
				}
			}
			UnitSndPlayPlayerEvent(ptPlayer, 19);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(26, UnitGetId(hCursorItem), 5);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 2:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(27, UnitGetId(hCursorItem), 5);
			ItemCreateStatList(hLoc4);
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
			sgdwInv1013db70 = bResult;
			break;
		}
		break;
	case 3:
		if (UIInvTestTakeState())
		{
			if (!ItemTestStatListOrPlayerState(hLoc5))
				if (UIInvThrottleAction())
				{
					MsgSendCommandWord(28, 5);
					ItemCreateStatList(hLoc5);
					bResult = TRUE;
					sgdwInv1013db70 = bResult;
				}
			return bResult;
		}
		if ((int)sgInventoryMode < 19 && hLoc5 != NULL && UINPCMenuStartTransaction(ptPlayer, hLoc5, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
		{
			sgInventoryMode = 5;
			CursorSetHeldItem(NULL);
		}
		break;
	case 4:
		if (sgInventoryMode == 4)
		{
			if (hLoc4 != NULL)
				if (UINPCMenuStartTransaction(ptPlayer, hLoc4, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
			break;
		}
		if (!ItemTestStatListOrPlayerState(hLoc4))
			if (UIInvThrottleAction())
			{
				MsgSendCommandWord(28, 4);
				ItemCreateStatList(hLoc4);
				bResult = TRUE;
				sgdwInv1013db70 = bResult;
			}
		break;
	case 5:
		if (!ItemTestStatListOrPlayerState(hLoc5))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(29, UnitGetId(hCursorItem), 5);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 7:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc4) && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(30, UnitGetId(hCursorItem), 5);
			ItemCreateStatList(hCursorItem);
			ItemCreateStatList(hLoc4);
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
		}
		break;
	case 6:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
		{
			MsgSendCommandTwoDwords(33, UnitGetId(hCursorItem), UnitGetId(hLoc5));
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
		}
		break;
	}
	return bResult;
}

static BOOL __fastcall UIInvBodyLocOnOther(UNIT *ptPlayer, INVENTORY *hInventory, int nLoc)
{
	int nClass;
	UNIT *hCursorItem;
	UNIT *hItem;
	UNIT *hPointer;
	BOOL bResult;

	bResult = FALSE;
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
		if (hPointer != NULL && hItem != NULL && !ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(39, UnitGetId(hItem), UnitGetId(hPointer));
			ItemCreateStatList(hItem);
			bResult = TRUE;
		}
	}
	else if (CursorGetState() == 8)
	{
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
		if (hItem != NULL && !ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
		{
			MsgSendCommandDword(76, UnitGetId(hItem));
			ItemCreateStatList(hItem);
			bResult = TRUE;
		}
	}
	else switch ((DWORD)INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 0))
	{
	case 0:
		if (hCursorItem != NULL)
		{
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1))
			{
				nClass = ITEMSGetClassSpecific(hCursorItem);
				if (nClass == 7 || nClass == UnitGetClass(ptPlayer))
				{
					UnitSndPlayPlayerEvent(ptPlayer, 20);
					return TRUE;
				}
			}
			UnitSndPlayPlayerEvent(ptPlayer, 19);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(26, UnitGetId(hCursorItem), (WORD)nLoc);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				sgdwInv1013db70 = TRUE;
				bResult = TRUE;
			}
		break;
	case 3:
		if (UIInvTestTakeState())
		{
			if (UIInvThrottleAction())
			{
				MsgSendCommandWord(28, (WORD)nLoc);
				sgdwInv1013db70 = TRUE;
				bResult = TRUE;
			}
		}
		else if ((int)sgInventoryMode < 19)
		{
			hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
			if (hItem != NULL)
				if (UINPCMenuStartTransaction(ptPlayer, hItem, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
		}
		break;
	case 5:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(29, UnitGetId(hCursorItem), (WORD)nLoc);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	}
	return bResult;
}

static BOOL UIInvTestPointOnGoldButton(int nX, int nY)
{
	return nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217;
}
static void __fastcall UIInvTakeOutsideClick(BOOL fHandled, int nX, int nY, _PARAMS *ptMsg)
{
	if (!fHandled && D2GfxGetResolution() == 2 && !UIPanelTestPointOnBelt(ptMsg) && nY <= gnScreenHeight - 48 && (ScrollGetSplit() != 1 || nX >= gnScreenWidth / 2))
	{
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		if (ScrollGetSplit() != 3 || sgInventoryMode || nX >= gnScreenWidth / 2)
		{
			ptMsg->dwHandled = 1;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			SMsgBreakHandlerChain(ptMsg);
		}
	}
}

void __stdcall UIInvOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	INVENTORY *hInventory;
	int nX, nY;
	int nLoc;
	BOOL bResult;
	BOOL fIn;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > gnScreenWidth)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	fIn = FALSE;
	hInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows())
	{
		if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && UIInvTestPointOnGoldButton(nX, nY) && (!sgInventoryMode || sgInventoryMode == 11 || sgInventoryMode == 12 || sgInventoryMode == 15))
		{
			sgdwInv1013dcc8 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64 && (!sgInventoryMode || sgInventoryMode == 19))
		{
			sgdwInv1013dd1c = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
		{
			sgdwInv1013dd1c = 1;
			UIChangeState(1, 1, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		bResult = FALSE;
		if (nX >= sgtPlayerCells.Left && nX <= sgtPlayerCells.Right && nY >= sgtPlayerCells.Top && nY <= sgtPlayerCells.Bottom)
		{
			bResult = UIInvClickGridBox(ptPlayer, hInventory, nX, nY, ptMsg->dwWParam, &sgtPlayerCells, 0);
			fIn = TRUE;
		}
		else
		{
			for (nLoc = 0; nLoc < 11; nLoc++)
			{
				if (nX >= sgatInvBodyLocs[nLoc].Left && nX <= sgatInvBodyLocs[nLoc].Right && nY >= sgatInvBodyLocs[nLoc].Top && nY <= sgatInvBodyLocs[nLoc].Bottom)
				{
					UNIT *hCursorItem;
					UNIT *hItem;

					hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
					if (CursorGetState() != 6)
						if (CursorGetState() != 8)
						{
							hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
							if (UIInvTestSocketItem(hCursorItem, hItem))
							{
								if (!ItemTestStatListOrPlayerState(hCursorItem))
									if (UIInvThrottleAction())
									{
										MsgSendCommandTwoDwords(40, UnitGetId(hCursorItem), UnitGetId(hItem));
										ItemCreateStatList(hCursorItem);
										SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
										fIn = TRUE;
									}
								bResult = FALSE;
								break;
							}
					}
					bResult = sgapfnInvBodyLoc[nLoc](ptPlayer, hInventory, nLoc);
					fIn = TRUE;
					break;
				}
			}
			if (!fIn)
				if (GameIsExpansion())
				{
					if (nX >= sgatInvBodyLocs[5].Left && nX <= sgatInvBodyLocs[5].Right && nY >= sgatInvBodyLocs[5].Top - 24 && nY < sgatInvBodyLocs[5].Top || nX >= sgatInvBodyLocs[4].Left && nX <= sgatInvBodyLocs[4].Right && nY >= sgatInvBodyLocs[4].Top - 24 && nY < sgatInvBodyLocs[4].Top)
					{
						ptMsg->dwHandled = 1;
						UIInvSwapWeapons();
						SMsgBreakHandlerChain(ptMsg);
						return;
					}
				}
		}
		ptMsg->dwResult = 0;
		ptMsg->dwHandled = 1;
		if (!bResult)
		{
			if (CursorGetState() == 6)
				UISendCursorItemBack();
			else if (CursorGetState() == 8)
				MsgSendCommandDword(76, (DWORD)-1);
		}
		SMsgBreakHandlerChain(ptMsg);
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
	}
	else
	{
		switch (sgInventoryMode)
		{
		case 11:
			if (nX < sgtTrade2Cells.Left || nX > sgtTrade2Cells.Right || nY < sgtTrade2Cells.Top || nY > sgtTrade2Cells.Bottom)
				break;
			bResult = UIInvClickGridBox(ptPlayer, hInventory, nX, nY, ptMsg->dwWParam, &sgtTrade2Cells, 2);
			ptMsg->dwResult = 0;
			ptMsg->dwHandled = 1;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
			SMsgBreakHandlerChain(ptMsg);
			if (bResult)
				UITradeWithdrawAccept();
			return;
		case 12:
			{
				int nLeft, nRight, nTop, nBottom;

				if (GameIsExpansion())
				{
					nLeft = sgtBigBankSlots.Left;
					nRight = sgtBigBankSlots.Right;
					nTop = sgtBigBankSlots.Top;
					nBottom = sgtBigBankSlots.Bottom;
				}
				else
				{
					nLeft = sgtInvBankGrid.Left;
					nRight = sgtInvBankGrid.Right;
					nTop = sgtInvBankGrid.Top;
					nBottom = sgtInvBankGrid.Bottom;
				}
				if (nX < nLeft || nX > nRight || nY < nTop || nY > nBottom)
					break;
				if (GameIsExpansion())
					UIInvClickGridBox(ptPlayer, hInventory, nX, nY, ptMsg->dwWParam, &sgtBigBankSlots, 4);
				else
					UIInvClickGridBox(ptPlayer, hInventory, nX, nY, ptMsg->dwWParam, &sgtInvBankGrid, 4);
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				sgdwInvPlace = 0;
				sgdwInv1013db6c = 0;
				sghSelItem = NULL;
				sghInv1013db7c = NULL;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		case 14:
			if (nX < sgtHoradricCubeGridTxt.Left || nX > sgtHoradricCubeGridTxt.Right || nY < sgtHoradricCubeGridTxt.Top || nY > sgtHoradricCubeGridTxt.Bottom)
				break;
			UIInvClickGridBox(ptPlayer, hInventory, nX, nY, ptMsg->dwWParam, &sgtHoradricCubeGridTxt, 3);
			ptMsg->dwResult = 0;
			ptMsg->dwHandled = 1;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		ptMsg->dwHandled = 0;
	}
	UIInvTakeOutsideClick(fIn, nX, nY, ptMsg);
}

static void __fastcall UIInvCalcItemBox(UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, int *pnX, int *pnY)
{
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwCol;
	DWORD dwRow;
	BYTE bWidth;
	BYTE bHeight;
	int n;

#line 5327
	D2ASSERT(hItem);
	dwCol = (dwX - ptGrid->Left) / ptGrid->BoxWidth;
	dwRow = (dwY - ptGrid->Top) / ptGrid->BoxHeight;
	ITEMSGetItemDimensions(hItem, &bWidth, &bHeight);
	GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
	if (bWidth % 2 == 0)
		dwCol = ((dwWidth >> 2) - ptGrid->Left + dwX) / ptGrid->BoxWidth;
	if (bWidth == ptGrid->gridX)
		dwCol = ptGrid->gridX >> 1;
	if (bHeight % 2 == 0)
		dwRow = ((dwHeight >> 2) - ptGrid->Top + dwY) / ptGrid->BoxHeight;
	if (bHeight == ptGrid->gridY)
		dwRow = ptGrid->gridY >> 1;
	*pnX = (int)dwCol;
	*pnY = (int)dwRow;
	if (bWidth > 1)
	{
		bWidth >>= 1;
		n = *pnX - bWidth;
		*pnX = n < 0 ? 0 : n;
	}
	if (bHeight > 1)
	{
		bHeight >>= 1;
		n = *pnY - bHeight;
		*pnY = n < 0 ? 0 : n;
	}
}

static BOOL UIInvTestPickUpState(void)
{
	switch (sgInventoryMode)
	{
	case 0: case 1: case 2: case 11: case 12: case 14: case 19:
		return TRUE;
	case 3: case 4: case 5:
		return FALSE;
	}
	return FALSE;
}

static BOOL __fastcall UIInvClickGridBox(UNIT *ptPlayer, INVENTORY *hInventory, int nX, int nY, DWORD dwKeyFlags, INVGRIDTXT *ptGrid, BYTE bPage)
{
	UNIT *hCursorItem;
	UNIT *hItem;
	UNIT *hPointer;
	ITEMSTXT *ptItemStats;
	DWORD dwRecord;
	DWORD dwCol, dwRow;
	int nItemX, nItemY;
	BOOL fPlayer;
	BOOL bResult;

	bResult = FALSE;
	if (bPage == 255)
	{
#line 5430
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", bPage, __LINE__, D2_THIS_FILE);
		return FALSE;
	}
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
	dwRecord = UnitGetInvRecordIndex(ptPlayer, bPage, GameIsExpansion());
	dwCol = (DWORD)(nX - ptGrid->Left) / ptGrid->BoxWidth;
	dwRow = (DWORD)(nY - ptGrid->Top) / ptGrid->BoxHeight;
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		hItem = (UNIT *)INVENTORYGetItemAt(hInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
		if (hPointer != NULL && hItem != NULL)
		{
			bResult = TRUE;
			if (!ItemTestStatListOrPlayerState(hItem))
			{
				if (ptPlayer == UnitGetPlayer() && bPage != 1 && bPage != 2 && UIInvThrottleAction())
				{
					MsgSendCommandTwoDwords(39, UnitGetId(hItem), UnitGetId(hPointer));
					ItemCreateStatList(hItem);
				}
				else
					bResult = FALSE;
			}
		}
	}
	else if (CursorGetState() == 8)
	{
		hItem = (UNIT *)INVENTORYGetItemAt(hInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
		if (hItem != NULL)
		{
			bResult = TRUE;
			if (!ItemTestStatListOrPlayerState(hItem))
			{
				if (ptPlayer == UnitGetPlayer() && bPage != 1 && bPage != 2 && UIInvThrottleAction())
				{
					MsgSendCommandDword(76, UnitGetId(hItem));
					ItemCreateStatList(hItem);
				}
				else
					bResult = FALSE;
			}
		}
	}
	else
	{
		if (hCursorItem == NULL)
		{
			hItem = (UNIT *)INVENTORYGetItemAt(hInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
			if (hItem != NULL)
			{
				fPlayer = ptPlayer == UnitGetPlayer();
				if (UIInvTestPickUpState() && fPlayer == TRUE)
				{
					if (!ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
					{
						if (GetAsyncKeyState(VK_CONTROL) & 32768)
						{
							DWORD dwNpcId;

							if (UINPCMenuGetActiveId(&dwNpcId))
							{
								UNIT *ptNpc = UnitGetFromId(dwNpcId, UNIT_MONSTER);

								if (ptNpc != NULL)
								{
									int nPrice = ITEMSGetPrice(UnitGetPlayer(), hItem, GameGetDifficulty(), UINPCMenuGetFirstQuestRecord(), UnitGetClass(ptNpc), 1);
									MsgSendCommandFourDwords(51, UnitGetId(ptNpc), UnitGetId(hItem), UnitGetMode(hItem), nPrice);
								}
							}
						}
						else if ((dwKeyFlags & 4) && ITEMSGetTypeBelt(hItem) && !ITEMSDataGetPage(hItem))
						{
							MsgSendCommandDword(99, UnitGetId(hItem));
							SoundInstCreateOrReuse(235, NULL, 0, 0, 0);
						}
						else
						{
							MsgSendCommandDword(25, UnitGetId(hItem));
							sgdwInv1013db70 = TRUE;
						}
						bResult = TRUE;
						ItemCreateStatList(hItem);
					}
				}
				else if ((int)sgInventoryMode < 19 && UINPCMenuStartTransaction(ptPlayer, hItem, fPlayer, nX, nY, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
			}
		}
		else
		{
			UNIT *hFound;
			DWORD dwCount;
			UNIT *hSwap;
			BOOL fPlace;

			INVENTORYTestPlaceAt(hInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hFound, (int *)&dwCount, bPage);
			hSwap = NULL;
			fPlace = TRUE;
			if (dwCount > 1)
			{
				UNIT *hBox = NULL;

				INVENTORYTestSwapAt(hInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hBox, bPage, 1);
				if (hBox != NULL && ((ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(hBox)))->code == INV_CODE_BOX)
				{
					hFound = hBox;
					goto PutInBox;
				}
			}
			if (hFound != NULL && dwCount == 1)
			{
				if (ITEMSTestCanStack(hCursorItem, hFound))
				{
					if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen() && bPage != 2)
					{
						MsgSendCommandTwoDwords(33, UnitGetId(hCursorItem), UnitGetId(hFound));
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
						bResult = TRUE;
					}
				}
				else if (sgnInvPlaceX >= 0 && sgnInvPlaceY >= 0)
				{
					if (UIInvTestSocketItem(hCursorItem, hFound) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
					{
						MsgSendCommandTwoDwords(40, UnitGetId(hCursorItem), UnitGetId(hFound));
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
						fPlace = FALSE;
						bResult = TRUE;
					}
					if (ITEMSIsA(hCursorItem, INV_TYPE_16) &&
						ITEMSIsA(hFound, ITEMTYPE_BOOK) && ITEMSDataGetMagicSuffixAt(hCursorItem, 0) == ITEMSDataGetMagicSuffixAt(hFound, 0) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
					{
						UISpellselUnbindEmptyScrollKeys();
						MsgSendCommandTwoDwords(41, UnitGetId(hCursorItem), UnitGetId(hFound));
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
						fPlace = FALSE;
						bResult = TRUE;
					}
					if (((ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(hFound)))->code == INV_CODE_BOX)
					{
PutInBox:
						if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
						{
							int nCubeX, nCubeY;
							int nCubeRecord = UnitGetInvRecordIndex(ptPlayer, 3, GameIsExpansion());
							if (INVENTORYFindFreeSpace(hInventory, hCursorItem, nCubeRecord, &nCubeY, &nCubeX, 3))
							{
								MsgSendCommandTwoDwords(42, UnitGetId(hCursorItem), UnitGetId(hFound));
								ItemCreateStatList(hCursorItem);
								SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
								bResult = TRUE;
							}
							else
								UnitSndPlayPlayerEvent(ptPlayer, 19);
							goto Done;
						}
					}
					if (fPlace)
					{
						if (INVENTORYTestSwapAt(hInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hSwap, bPage, 0) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && bPage != 2)
						{
							MsgSendCommandFourDwords(31, UnitGetId(hCursorItem), UnitGetId(hSwap), (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY);
							ItemCreateStatList(hCursorItem);
							SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
							bResult = TRUE;
						}
					}
				}
			}
			else
			{
				UNIT *hFoundAt;
				int nCountAt;
				int nPlaceX, nPlaceY;

				if (bPage == 3)
				{
					ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(hCursorItem));
#line 5655
					D2ASSERT(ptItemStats);
					if (ptItemStats->code == INV_CODE_BOX)
						return TRUE;
				}
				UIInvCalcItemBox(hCursorItem, (DWORD)nX, (DWORD)nY, ptGrid, &nPlaceX, &nPlaceY);
				if (INVENTORYTestPlaceAt(hInventory, hCursorItem, nPlaceX, nPlaceY, dwRecord, &hFoundAt, &nCountAt, bPage) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
				{
					MsgSendCommandFourDwords(24, UnitGetId(hCursorItem), (DWORD)nPlaceX, (DWORD)nPlaceY, bPage);
					ItemCreateStatList(hCursorItem);
					SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
					bResult = TRUE;
				}
			}
		}
Done:
		return bResult;
	}
	return bResult;
}

void __stdcall UIInvOnLButtonUp(_PARAMS *ptMsg)
{
	INVENTORY *hInventory;
	int nX;
	int nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	hInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestPointOnBelt(ptMsg))
	{
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
		{
			UIChangeState(1, 1, 0);
			return;
		}
		INVENTORYGetCursorItem(hInventory);
	}
	if (sgdwInv1013dcc8 && !sgInventoryMode)
	{
		sgdwInv1013dcc8 = 0;
		if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
			UICreateNumberBox(1);
	}
	GameButtonsClear();
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom && !UIPanelTestPointOnBelt(ptMsg))
	{
		ptMsg->dwResult = 0;
		ptMsg->dwHandled = 1;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall UIInvOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *hItem;
	UNIT *hHand;
	INVENTORY *hInventory;
	int nX, nY;
	int nLoc;
	BOOL fFound;
	BOOL fTwoHanded;
	BYTE bPage;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (!sgdwInv100fabe0)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	hInventory = ptPlayer->ptInventory;
	fFound = FALSE;
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		if (nX >= sgtPlayerCells.Left && nX <= sgtPlayerCells.Right && nY >= sgtPlayerCells.Top && nY <= sgtPlayerCells.Bottom)
		{
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			UIInvSelectGridPlace(ptPlayer, hInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtPlayerCells, 0);
			sgdwInvBodyLoc = 0;
			sgdwInv100fabe4 = 1;
			return;
		}
		for (nLoc = 0; nLoc < 11; nLoc++)
		{
			if (nX >= sgatInvBodyLocs[nLoc].Left && nX <= sgatInvBodyLocs[nLoc].Right && nY >= sgatInvBodyLocs[nLoc].Top && nY <= sgatInvBodyLocs[nLoc].Bottom)
			{
				if (INVENTORYGetCursorItem(hInventory) != NULL)
				{
					sgnInvPlaceX = -1;
					sgnInvPlaceY = -1;
					sgdwInv1013db6c = 1;
					sgdwInvBodyLoc = (DWORD)nLoc;
					sghSelItem = NULL;
					sghInv1013db7c = NULL;
				}
				else
				{
					fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, hInventory) == 2;
					hItem = (UNIT *)INVENTORYGetLocSlot(ptPlayer->ptInventory, nLoc);
					if ((nLoc == 4 || nLoc == 5) && fTwoHanded)
					{
						hHand = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
						if (hHand == NULL)
							hHand = (UNIT *)INVENTORYGetLocSlot(ptPlayer->ptInventory, 5);
						if (hHand != NULL && hItem != NULL && !ITEMSIsA(hHand, 35) && !ITEMSIsA(hItem, 35) && !ITEMSIsA(hHand, 27) && !ITEMSIsA(hItem, 27))
							hItem = hHand;
						if (hHand != NULL && hItem == NULL && sgInventoryMode == 4)
							hItem = hHand;
					}
					if (hItem != NULL)
					{
						sgdwInv1013db6c = 1;
						if (hItem != sghInv1013db7c)
						{
							sgnInvTextX = (sgatInvBodyLocs[nLoc].Right + sgatInvBodyLocs[nLoc].Left) / 2;
							sgnInvTextY = sgatInvBodyLocs[nLoc].Top;
							sgnInvTextLowX = sgnInvTextX;
							sgnInvTextLowY = sgatInvBodyLocs[nLoc].Bottom;
							sghSelItem = hItem;
							sghInv1013db7c = hItem;
						}
					}
					else
					{
						sgdwInv1013db6c = 0;
						sghSelItem = NULL;
						sghInv1013db7c = NULL;
					}
				}
				fFound = TRUE;
				break;
			}
		}
		if (!fFound)
		{
			sgdwInvBodyLoc = 0;
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
	}
	else if (sgInventoryMode == 11)
	{
		bPage = sgbInvPage;
		if (nX > sgtInvTrade1Grid.Left && nX < sgtInvTrade1Grid.Right && nY >= sgtInvTrade1Grid.Top && nY <= sgtInvTrade1Grid.Bottom)
		{
			sgbInvPage = 1;
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			UIInvSelectGridPlace(ptPlayer, hInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvTrade1Grid, 1);
			fFound = TRUE;
		}
		else if (nX > sgtTrade2Cells.Left && nX < sgtTrade2Cells.Right && nY >= sgtTrade2Cells.Top && nY <= sgtTrade2Cells.Bottom)
		{
			sgbInvPage = 2;
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			UIInvSelectGridPlace(ptPlayer, hInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtTrade2Cells, 2);
			fFound = TRUE;
		}
		sgbInvPage = bPage;
		if (!fFound)
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
		return;
	}
	else if (sgInventoryMode == 12)
	{
		BYTE bBankPage = sgbInvPage;

		if (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
		{
			sgbInvPage = 4;
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			if (GameIsExpansion())
				UIInvSelectGridPlace(ptPlayer, hInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtBigBankSlots, 4);
			else
				UIInvSelectGridPlace(ptPlayer, hInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvBankGrid, 4);
		}
		else
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
		sgbInvPage = bBankPage;
		return;
	}
	else if (sgInventoryMode == 14)
	{
		bPage = sgbInvPage;
		if (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom)
		{
			sgbInvPage = 3;
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			UIInvSelectGridPlace(ptPlayer, hInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtHoradricCubeGridTxt, 3);
		}
		else
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
		sgbInvPage = bPage;
		return;
	}
	else if (UIGetState(36))
		ptMsg->dwHandled = 0;
	else
	{
		ptMsg->dwHandled = 0;
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		sgdwInv100fabe4 = 0;
	}
}

static void __fastcall UIInvSelectGridPlace(UNIT *ptPlayer, INVENTORY *hInventory, UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, BYTE bPage)
{
	UNIT *hFound;
	DWORD dwRecord;

	DWORD dwCol, dwRow;
	int nItemX, nItemY;
	DWORD dwHeight;
	int n;

	dwRecord = UnitGetInvRecordIndex(ptPlayer, bPage, GameIsExpansion());
	dwCol = (dwX - ptGrid->Left) / ptGrid->BoxWidth;
	dwRow = (dwY - ptGrid->Top) / ptGrid->BoxHeight;
	if (hItem != NULL)
	{
		DWORD dwWidth;
		BYTE bWidth;
		BYTE bHeight;
		ITEMSGetItemDimensions(hItem, &bWidth, &bHeight);
		GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
		if (bWidth % 2 == 0)
			dwCol = ((dwWidth >> 2) - ptGrid->Left + dwX) / ptGrid->BoxWidth;
		if (bWidth == ptGrid->gridX)
			dwCol = ptGrid->gridX >> 1;
		if (bHeight % 2 == 0)
			dwRow = ((dwHeight >> 2) - ptGrid->Top + dwY) / ptGrid->BoxHeight;
		if (bHeight == ptGrid->gridY)
			dwRow = ptGrid->gridY >> 1;
		if (bWidth > 1)
		{
			n = (int)dwCol - (bWidth >> 1);
			if (n < 0)
				n = 0;
			dwCol = (DWORD)n;
			if ((int)(bWidth + dwCol) > (int)ptGrid->gridX)
				return;
		}
		if (bHeight > 1)
		{
			n = (int)dwRow - (bHeight >> 1);
			if (n < 0)
				n = 0;
			dwRow = (DWORD)n;
			if ((int)(bHeight + dwRow) > (int)ptGrid->gridY)
				return;
		}
		sgnInvPlaceY = (int)dwRow;
		sgnInvPlaceX = (int)dwCol;
		sgdwInvPlace = 1;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		return;
	}
	{
		int nUnitX, nUnitY;
		BYTE bWidth;
		BYTE bHeight;

		hFound = (UNIT *)INVENTORYGetItemAt(hInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
		if (hFound != NULL)
		{
			sgdwInvPlace = 1;
			if (hFound != sghInv1013db7c)
			{
				ITEMSGetItemDimensions(hFound, &bWidth, &bHeight);
				nUnitX = (int)ClientUnitGetX(hFound);
				nUnitY = (int)ClientUnitGetY(hFound);
				sgnInvTextX = (bWidth * ptGrid->BoxWidth) / 2 + ptGrid->BoxWidth * nUnitX + ptGrid->Left;
				sgnInvTextY = ptGrid->BoxHeight * nUnitY + ptGrid->Top;
				sgnInvTextLowX = sgnInvTextX;
				sgnInvTextLowY = (bHeight + nUnitY) * ptGrid->BoxHeight + ptGrid->Top;
				sghSelItem = hFound;
				sghInv1013db7c = hFound;
			}
		}
		else
		{
			sgdwInvPlace = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
	}
}

void __stdcall UIInvOnRButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	INVENTORY *hInventory;
	UNIT *hItem;
	int nX, nY;
	int i;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	hInventory = ptPlayer->ptInventory;
	if (UIPanelTestPointOnBelt(ptMsg))
		return;
	if (nX < sgtInvPlayerBox.Left || nX >= sgtInvPlayerBox.Right || nY < sgtInvPlayerBox.Top || nY > sgtInvPlayerBox.Bottom)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	if (nX < sgtPlayerCells.Left || nX > sgtPlayerCells.Right || nY < sgtPlayerCells.Top || nY > sgtPlayerCells.Bottom)
		ptMsg->dwHandled = 0;
	else if (UIInvUseItemAt(ptPlayer, hInventory, nX, nY, 0))
	{
		if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			ptPlayer = UnitGetPlayer();
			hInventory = ptPlayer->ptInventory;
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			CursorSetHeldItem(hItem);
		}
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (sgInventoryMode)
	{
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		else if (CursorGetState() == 8)
			MsgSendCommandDword(76, (DWORD)-1);
		else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			ptPlayer = UnitGetPlayer();
			hInventory = ptPlayer->ptInventory;
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
			CursorSetHeldItem(hItem);
		}
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, (DWORD)-1);
	return;
}

static BOOL __fastcall UIInvUseItemAt(UNIT *ptPlayer, INVENTORY *hInventory, int nX, int nY, BYTE bPage)
{
	DWORD dwRecord;
	DWORD dwCol, dwRow;
	int nItemX, nItemY;
	DWORD dwPlayerX, dwPlayerY;
	UNIT *hItem;
	DWORD dwClassId;
	ITEMSTXT *ptItemStats;

	dwRecord = UnitGetInvRecordIndex(ptPlayer, bPage, GameIsExpansion());
	if (!bPage)
	{
		dwCol = (DWORD)(nX - sgtPlayerCells.Left) / sgtPlayerCells.BoxWidth;
		dwRow = (DWORD)(nY - sgtPlayerCells.Top) / sgtPlayerCells.BoxHeight;
	}
	else if (GameIsExpansion())
	{
		dwCol = (DWORD)(nX - sgtBigBankSlots.Left) / sgtBigBankSlots.BoxWidth;
		dwRow = (DWORD)(nY - sgtBigBankSlots.Top) / sgtBigBankSlots.BoxHeight;
	}
	else
	{
		dwCol = (DWORD)(nX - sgtInvBankGrid.Left) / sgtInvBankGrid.BoxWidth;
		dwRow = (DWORD)(nY - sgtInvBankGrid.Top) / sgtInvBankGrid.BoxHeight;
	}
	hItem = (UNIT *)INVENTORYGetItemAt(hInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
	if (hItem != NULL)
	{
		if (INVENTORYGetCursorItem(hInventory) == NULL && ITEMSTestTypeTransmogrify(hItem))
		{
			if (!ItemTestStatListOrPlayerState(hItem))
			{
				MsgSendCommandDword(76, UnitGetId(hItem));
				ItemCreateStatList(hItem);
				return TRUE;
			}
		}
		else if (ITEMSGetTypeUseable(hItem))
		{
			dwPlayerX = ClientUnitGetX(ptPlayer);
			dwPlayerY = ClientUnitGetY(ptPlayer);
			if (!ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
			{
				if (UIGetState(25) && ITEMSGetTypeCode(hItem) == 544763746)
					sgfInvCubeFromStash = TRUE;
				MsgSendCommandThreeDwords(32, UnitGetId(hItem), dwPlayerX, dwPlayerY);
				ItemCreateStatList(hItem);
				SoundInstCreateOrReuse(ItemGetSoundRemapped(hItem), NULL, 0, 0, 0);
				sgdwInvPlace = 0;
				return TRUE;
			}
		}
		else if (ITEMSGetTypeUnique(hItem))
		{
			dwClassId = UnitGetClass(hItem);
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
			if (ptItemStats->code == 544436852 || ptItemStats->code == 544435042 || ptItemStats->code == 543452002)
				UITextOpenScroll(hItem, ptItemStats);
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall UIInvClearDescAndSelection(void)
{
	sgnInvTextX = -1;
	sgnInvTextY = -1;
	sgnInvTextLowX = -1;
	sgnInvTextLowY = -1;
	sgnInvPlaceX = -1;
	sgnInvPlaceY = -1;
	sgdwInvPlace = 0;
	sgdwInv1013db6c = 0;
	sghSelItem = NULL;
	sghInv1013db7c = NULL;
}

void __fastcall UIInvForgetDescribedItem(UNIT *ptUnit)
{
	if (sghSelItem == ptUnit)
		UIInvClearDescAndSelection();
}

static void __fastcall UIInvSelectNPCTradePage(BYTE bPage)
{
	int anCount[5];
	DWORD dwId;
	UNIT *ptNpc;
	UNIT *hItem;
	BYTE bItemPage;
	int nTries;
	int i;

	if (bPage >= 5)
		bPage = 0;
	if (sgdwInv1013db8c)
		return;
	if (!(!UINPCMenuGetActiveId(&dwId)))
	{
		ptNpc = UnitGetFromId(dwId, 1);
		if (ptNpc == NULL)
			return;
		if (ptNpc->ptInventory == NULL)
			return;
		hItem = INVENTORYGetCategoryListHead(ptNpc->ptInventory);
		for (i = 0; i < 5; i++)
			anCount[i] = 0;
		while (hItem != NULL)
		{
			bItemPage = ITEMSDataGetPage(INVENTORYNodeGetKeyA(hItem));
			if (bItemPage < 5)
				anCount[bItemPage]++;
			hItem = INVENTORYNodeGetNext(hItem);
		}
		nTries = 0;
		sgbInvPage = bPage;
			for (i = 0; i < sgnInvTabs; i++)
		{
			sgatInvTab[i].dwSelected = 0;
			sgatInvTab[i].dwEnabled = anCount[i] != 0;
		}
		if (!anCount[bPage])
		{
			do
			{
				sgbInvPage++;
				nTries++;
				if (sgbInvPage > sgbNPCMaxPages || sgbInvPage == 255)
					sgbInvPage = 0;
			} while (!anCount[sgbInvPage] && nTries < 4); }
		sgatInvTab[sgbInvPage].dwSelected = 1;
		return; }
	return;
}

void __fastcall UIInvCloseNPCTrade(void)
{
	sgInventoryMode = 0;
	sgbInvPage = 0;
	sgdwInv1013dcc8 = 0;
	sgnInvPointX = 0;
	sgnInv1013db10 = 0;
	if (sghInv6fbf69fc != NULL)
	{
		ArchiveFreeCel(sghInv6fbf69fc);
		sghInv6fbf69fc = NULL;
	}
	sgdwInv1013dae0 = 0;
}

static __inline void __fastcall UIInvSetBuyTab(int nTab);

static __inline void __fastcall UIInvSetSellTab(int nTab);

static __inline void __fastcall UIInvSetRepairTab(int nTab);

static __inline void __fastcall UIInvSetRepairAllTab(int nTab);

static __inline DWORD UnitGetClassNoTest(UNIT *ptUnit)
{
	return ptUnit->dwClassId;
}

static void UIInvSetNPCTradeTabs(void)
{
	DWORD dwGamble;
	DWORD dwId;
	UNIT *ptNpc;
	int nClass;
	int nTab;
	int i;

	dwGamble = UINPCMenuIsGamble();
	if (!UINPCMenuGetActiveId(&dwId))
		return;
	ptNpc = UnitGetFromId(dwId, 1);
	if (ptNpc == NULL)
		return;
	nTab = 0;
	if (dwGamble)
	{
		sgbNPCMaxPages = 1;
		UIInvSetBuyTab(nTab);
		nTab++;
		UIInvSetSellTab(nTab);
		nTab++;
		UIInvClearTab(nTab);
		nTab++;
		sgatInvTabs[nTab].dwEnabled = 1;
		sgatInvTabs[nTab].wString = 4144;
		sgatInvTabs[nTab].dwInventoryMode = 9;
		sgatInvTabs[nTab].wFrame = 10;
		nTab++;
	}
	else
	{
		nClass = -1;
		if (ptNpc != NULL)
			nClass = ptNpc->dwClassId;
		switch (nClass)
		{
		case 154:
		case 178:
		case 253:
		case 257:
		case 511:
			sgbNPCMaxPages = 3;
			UIInvSetBuyTab(nTab);
			nTab++;
			UIInvSetSellTab(nTab);
			nTab++;
			UIInvSetRepairTab(nTab);
			nTab++;
			UIInvSetRepairAllTab(nTab);
			nTab++;
			break;
		case 147:
		case 148:
		case 177:
		case 199:
		case 202:
		case 252:
		case 254:
		case 255:
		case 405:
		case 512:
		case 513:
			sgbNPCMaxPages = 3;
			UIInvSetBuyTab(nTab);
			nTab++;
			UIInvSetSellTab(nTab);
			nTab++;
			UIInvClearTab(nTab);
			nTab++;
			break;
		default:
			sgnInvPageTabs = 0;
			return;
		}
		if (nTab < 4)
		{
			sgatInvTabs[nTab].dwEnabled = 1;
			sgatInvTabs[nTab].wString = 4144;
			sgatInvTabs[nTab].dwInventoryMode = 9;
			sgatInvTabs[nTab].wFrame = 10;
			nTab++;
		}
	}
	sgnInvPageTabs = nTab;
	sgnInvPageTabRow = nTab - 1;
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
}

void __fastcall UIInvOpenNPCTrade(void)
{
	DWORD dwId2;
	UNIT *ptNpc;
	BOOL fTick;
	int i;

	sgnInv1013dbc8 = -1;
	sgbInvPage = 0;
	sgdwInv1013dcc8 = 0;
	sgdwInv1013d9f8 = 0;
	for (i = 0; i < sgnInvTabs; i++)
	{
		sgatInvTab[i].dwSelected = 0;
		sgatInvTab[i].dwEnabled = 0;
	}
	sgdwInv1013db70 = 0;
	sgInventoryMode = 1;
	UIInvSetNPCTradeTabs();
	if (!UINPCMenuGetActiveId(&dwId2))
		return;
	ptNpc = UnitGetFromId(dwId2, 1);
	fTick = FALSE;
	if (ptNpc != NULL)
	{
		switch (UnitGetClassNoTest(ptNpc))
		{
		case 154:
		case 511:
			fTick = TRUE;
			sgbInvPage = 1;
			break;
		case 148:
		case 177:
		case 178:
		case 202:
		case 252:
		case 253:
		case 255:
		case 257:
		case 405:
		case 513:
			fTick = TRUE;
			sgbInvPage = 3;
			break;
		case 147:
		case 512:
			fTick = TRUE;
			sgbInvPage = 0;
			break;
		}
	}
	UIInvSelectNPCTradePage(sgbInvPage);
	if (fTick)
		sgdwInv1013db8c = GetTickCount() + 500;
}

void __fastcall UIInvSetNPCPageRefresh(UNIT *hUnit)
{
	sgdwInv1013db94 = 1;
}

void __fastcall UIInvSetUseItemMode(void)
{
	sgbInvPage = 0;
	sgInventoryMode = 19;
}

void __fastcall UIInvEndBuySellVerify(void)
{
	int i;

	if (sgInventoryMode != BUYSELL_VERIFY)
	{
		ErrorManagerLog("Inventory mode is %d\n", sgInventoryMode);
		return;
	}
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

void __fastcall UIInvSetBuySellWaitingChecked(void)
{
#line 7783
	D2ASSERT(sgInventoryMode == BUYSELL_VERIFY);
	sgInventoryMode = BUYSELL_WAITING_FOR_RESULTS;
}

BOOL __fastcall UIInvSetBuySellWaiting(void)
{
	if (sgInventoryMode == BUYSELL_WAITING_FOR_RESULTS)
		return FALSE;
	sgInventoryMode = BUYSELL_WAITING_FOR_RESULTS;
	return TRUE;
}

void __fastcall UIInvEndBuySellWaiting(void)
{
	int i;

	sgnInv1013dbc8 = -1;
	for (i = 0; i < sgnInvPageTabs; i++)
	{
		if (sgatInvTabs[i].dwPressed)
		{
			sgnInv1013dbc8 = i;
			break;
		}
	}
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

void __fastcall UIInvSetBuySellDisplaying(void)
{
	sgInventoryMode = BUYSELL_DISPLAYING_RESULTS;
}

void __fastcall UIInvEndBuySellDisplaying(void)
{
	int i;

#line 7833
	D2ASSERT(sgInventoryMode == BUYSELL_DISPLAYING_RESULTS);
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

static __inline void __fastcall UIInvSetRepairAllTab(int nTab)
{
	sgatInvTabs[nTab].wString = 10095;
	sgatInvTabs[nTab].dwInventoryMode = 1;
	sgatInvTabs[nTab].dwCursorFrame = 8;
	sgatInvTabs[nTab].wFrame = 18;
	sgatInvTabs[nTab].dwEnabled = 1;
}

static __inline void __fastcall UIInvSetRepairTab(int nTab)
{
	sgatInvTabs[nTab].wString = 3338;
	sgatInvTabs[nTab].dwInventoryMode = 4;
	sgatInvTabs[nTab].dwCursorFrame = 1;
	sgatInvTabs[nTab].wFrame = 6;
	sgatInvTabs[nTab].dwEnabled = 1;
}

static __inline void __fastcall UIInvSetBuyTab(int nTab)
{
	sgatInvTabs[nTab].wString = 3335;
	sgatInvTabs[nTab].dwInventoryMode = 2;
	sgatInvTabs[nTab].dwCursorFrame = 3;
	sgatInvTabs[nTab].wFrame = 2;
	sgatInvTabs[nTab].dwEnabled = 1;
}

static __inline void __fastcall UIInvSetSellTab(int nTab)
{
	sgatInvTabs[nTab].wString = 3336;
	sgatInvTabs[nTab].dwInventoryMode = 3;
	sgatInvTabs[nTab].dwCursorFrame = 4;
	sgatInvTabs[nTab].wFrame = 4;
	sgatInvTabs[nTab].dwEnabled = 1;
}

static BOOL UIInvCursorOnButton(int nX, int nY)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	return nCursorX >= nX && nCursorX <= nX + 20 && nCursorY >= nY - 18 && nCursorY <= nY;
}

static void __fastcall UIInvClearTab(int nTab)
{
	sgatInvTabs[nTab].wString = 0;
	sgatInvTabs[nTab].dwInventoryMode = 1;
	sgatInvTabs[nTab].dwCursorFrame = 1;
	sgatInvTabs[nTab].wFrame = 0;
	sgatInvTabs[nTab].dwEnabled = 0;
}

DWORD __fastcall UIInvDrawGoldButton(int nKind)
{
	D2CELCONTEXT tCelContext;
	char szNumber[20];
	DWORD dwFont;
	DWORD dwGold;
	int nNumberX;
	int nNumberY;
	int nButtonX, nButtonY;
	int nCelX;
	int nWidth;
	BOOL fDown;

	dwFont = D2WinFontSet(1);
	Unicode wszText[60];
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	switch (nKind)
	{
	case 1:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
		nNumberX = gnScreenWidth - gnUiPanelX - 212;
		nNumberY = gnScreenHeight + gnUiPanelY - 72;
		nButtonX = gnScreenWidth - gnUiPanelX - 237;
		nButtonY = gnScreenHeight + gnUiPanelY - 69;
		nWidth = 89;
		fDown = sgdwInv1013dcc8 != 0;
		break;
	case 0:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 15, 0);
		nNumberX = gnUiPanelX + 165;
		if (GameIsExpansion())
		{
			nNumberY = gnScreenHeight + gnUiPanelY - 440;
			nButtonY = gnScreenHeight + gnUiPanelY - 438;
		}
		else
		{
			nNumberY = gnScreenHeight + gnUiPanelY - 244;
			nButtonY = gnScreenHeight + gnUiPanelY - 242;
		}
		nButtonX = gnUiPanelX + 73;
		nWidth = 77;
		fDown = sgdwInv1013dccc != 0;
		if (GameIsExpansion())
		{
			if (UIInvCursorOnButton(gnUiPanelX + 73, gnScreenHeight + gnUiPanelY - 438))
				D2WinFontSetHoverText(StrGetStringByIndex(4124), gnUiPanelX + 53, gnScreenHeight + gnUiPanelY - 458, 0, 0);
		}
		else
		{
			if (UIInvCursorOnButton(gnUiPanelX + 73, gnScreenHeight + gnUiPanelY - 242))
				D2WinFontSetHoverText(StrGetStringByIndex(4124), gnUiPanelX + 53, gnScreenHeight + gnUiPanelY - 262, 0, 0);
		}
		break;
	default:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 15, 0);
		nWidth = 77;
		nNumberX = D2WinFontGetTextWidth(StrGetStringByIndex(3315)) + gnUiPanelX + 21;
		nNumberY = gnScreenHeight + gnUiPanelY - 106;
		nButtonX = 0;
		nButtonY = 0;
		fDown = FALSE;
		break;
	}
	if (nKind != 3)
	{
		Unicode wszNumber[20];
		SStrPrintf(szNumber, 20, "%d", dwGold);
		Unicode::win2Unicode(wszNumber, szNumber, 19);
		if (nKind == 2)
			nNumberX = gnUiPanelX - (int)D2WinFontGetTextWidth(wszNumber) + 198;
		D2WinFontDrawText(wszNumber, nNumberX, nNumberY, 0, 0);
	}
	nCelX = nButtonX;
	switch (nKind)
	{
	case 1:
		if (sgdwInv1013dcc8)
			nButtonY++;
		tCelContext.hCelFile = sghInvGoldButton;
		tCelContext.dwFrame = (DWORD)fDown;
		D2GfxScaleDrawCel(&tCelContext, nCelX + 1, nButtonY - 2, -1, 5, 0);
		break;
	case 0:
		if (sgdwInv1013dccc)
			nButtonY++;
		tCelContext.hCelFile = sghInvGoldButton;
		tCelContext.dwFrame = (DWORD)fDown;
		D2GfxScaleDrawCel(&tCelContext, nCelX + 2, nButtonY - 2, -1, 5, 0);
		break;
	default:
		D2WinFontDrawText(StrGetStringByIndex(3315), gnUiPanelX + 21, nNumberY, 0, 0);
		break;
	}
	return D2WinFontSet(dwFont);
}

void __stdcall UIInvNPCTradeOnRButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *ptNpc;
	INVENTORY *hInventory;
	DWORD dwKind;
	int nX, nY;
	int i;

	ptPlayer = UnitGetPlayer();
	if (GameGetLeave() || ptPlayer == NULL || UnitTestNoControlUnitOrDead())
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX >= sgtPlayerCells.Left && nX <= sgtPlayerCells.Right && nY >= sgtPlayerCells.Top && nY <= sgtPlayerCells.Bottom)
	{
		UIInvOnRButtonDown(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
		return;
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, (DWORD)-1);
	else if (INVENTORYGetCursorItem(ptPlayer->ptInventory) == NULL)
	{
		if (sgInventoryMode == 1 || sgInventoryMode == 2)
		{
			if (nX >= 0 && nX <= sgtInvPlayerBox.Left && nY >= 0 && nY <= sgtInvPlayerBox.Bottom)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				if (nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom)
				{
					if (sghSelItem != NULL)
					{ DWORD dwId;
						if (UINPCMenuGetActiveId(&dwId))
						{
							ptNpc = UnitGetFromId(dwId, 1);
							if (ptNpc != NULL)
							{
								DWORD dwKeyFlags = ptMsg->dwWParam;

								if (sghSelItem != NULL && UINPCMenuStartTransaction(ptNpc, sghSelItem, FALSE, nX, nY, dwKeyFlags, 1, 0))
									CursorSetHeldItem(NULL);
							}
							else
							{
								for (i = 0; i < 4; i++)
									sgatInvTabs[i].dwPressed = 0;
								sgInventoryMode = 1;
								hInventory = UnitGetPlayer()->ptInventory;
								CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
							}
						}
						else
						{
							for (i = 0; i < 4; i++)
								sgatInvTabs[i].dwPressed = 0;
							sgInventoryMode = 1;
							hInventory = UnitGetPlayer()->ptInventory;
							CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
						}
					}
					else if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 4 || sgInventoryMode == 3)
					{
						hInventory = UnitGetPlayer()->ptInventory;
						if (INVENTORYGetCursorItem(hInventory) == NULL)
						{
							dwKind = CursorGetState();
							if (dwKind == 7 || dwKind == 1 || dwKind == 4)
							{
								for (i = 0; i < 4; i++)
									sgatInvTabs[i].dwPressed = 0;
								sgInventoryMode = 1;
								hInventory = UnitGetPlayer()->ptInventory;
								CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
							}
						}
					}
				}
				else if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 4 || sgInventoryMode == 3)
				{
					hInventory = UnitGetPlayer()->ptInventory;
					if (INVENTORYGetCursorItem(hInventory) == NULL)
					{
						dwKind = CursorGetState();
						if (dwKind == 7 || dwKind == 1 || dwKind == 4)
						{
							for (i = 0; i < 4; i++)
								sgatInvTabs[i].dwPressed = 0;
							sgInventoryMode = 1;
							hInventory = UnitGetPlayer()->ptInventory;
							CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
						}
					}
				}
			}
		}
		else if (sgInventoryMode == 14)
		{
			if (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom)
				UnitSndPlayPlayerEvent(ptPlayer, 19);
		}
		else if (sgInventoryMode == 12 && (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)))
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				UIInvOnRButtonDown(ptMsg);
			else if (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
				UIInvUseItemAt(ptPlayer, ptPlayer->ptInventory, nX, nY, 4);
			else
				UnitSndPlayPlayerEvent(ptPlayer, 19);
		}
		else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			hInventory = UnitGetPlayer()->ptInventory;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		}
	}
	else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
	{
		for (i = 0; i < 4; i++)
			sgatInvTabs[i].dwPressed = 0;
		sgInventoryMode = 1;
		hInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvNPCTradeOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 1 && sgInventoryMode != 2 && sgInventoryMode != 3 && sgInventoryMode != 4 && sgInventoryMode != 9)
		return;
	if (UIGetStateUnchecked(5))
		return;
	sgfInvNpcRowsCopied = FALSE;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dd28 = 0;
	UINPCMenuClosePanelAndEnd();
	sgnInvPointX = 0;
	sgnInv1013db10 = 0;
	UIInvClearDescAndSelection();
}

void __stdcall UIInvNPCTradeOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptNpc;
	INVENTORY *hNpcInventory;
	DWORD dwId;
	int nX, nY;

	if (sgInventoryMode && sgInventoryMode != 1 && sgInventoryMode != 3 && sgInventoryMode != 2 && sgInventoryMode != 4)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (CursorGetHeldItem() != NULL && nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= sgtNpcBox.Top && nY <= sgtNpcBox.Bottom)
		return;
	if (sgInventoryMode && UINPCMenuGetActiveId(&dwId))
	{
		ptNpc = UnitGetFromId(dwId, 1);
		if (ptNpc != NULL)
		{
			hNpcInventory = ptNpc->ptInventory;
			if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= sgtNpcBox.Top && nY <= sgtNpcBox.Bottom)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				if (nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom)
				{
					UIInvSelectGridPlace(ptNpc, hNpcInventory, NULL, (DWORD)nX, (DWORD)nY, &sgtStoreSlotsInfo, sgbInvPage);
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					sgdwInv100fabe4 = 0;
					return;
				}
			}
		}
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvNPCTradeOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptNpc;
	UNIT *hItem;
	int nX, nY;
	int nFound;
	int nActive;
	BOOL fActive;
	INVENTORY *hInventory;
	int i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (!sgInventoryMode || sgInventoryMode == 1 || sgInventoryMode == 3 || sgInventoryMode == 2 || sgInventoryMode == 4)
	{
		if (!UIPanelTestPointOnBelt(ptMsg) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64 && (!sgInventoryMode || sgInventoryMode == 1 || sgInventoryMode == 3 || sgInventoryMode == 2 || sgInventoryMode == 4))
		{
			sgdwInv1013dd1c = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (CursorGetHeldItem() != NULL)
		{
			DWORD dwId;
			DWORD dwPrice;
			DWORD dwKeyFlags;

			if (UIPanelTestPointOnBelt(ptMsg) == 1)
			{
				for (i = 0; i < 4; i++)
					sgatInvTabs[i].dwPressed = 0;
				sgInventoryMode = 1;
				hInventory = UnitGetPlayer()->ptInventory;
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
				return;
			}
			if (nX < 0 || nX > sgtInvPlayerBox.Left || nY < 0 || nY > sgtInvPlayerBox.Bottom)
			{
				UIInvOnLButtonDown(ptMsg);
				return;
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			if (nX < sgtStoreSlotsInfo.Left || nX > sgtStoreSlotsInfo.Right || nY < sgtStoreSlotsInfo.Top || nY > sgtStoreSlotsInfo.Bottom)
				return;
			if (CursorGetState() == 6 || !UINPCMenuGetActiveId(&dwId))
				return;
			ptNpc = UnitGetFromId(dwId, 1);
			if (ptNpc == NULL)
				return;
			Unicode wszPrice[64];

			if (!UINPCMenuFormatItemPrice(CursorGetHeldItem(), 1, &dwPrice, wszPrice, 64))
				return;
			dwKeyFlags = ptMsg->dwWParam;
			hItem = CursorGetHeldItem();
			if (hItem == NULL)
				return;
			if (UINPCMenuStartTransaction(ptNpc, hItem, TRUE, nX, nY, dwKeyFlags, 1, 0))
				CursorSetHeldItem(NULL);
			return;
		}
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			hInventory = UnitGetPlayer()->ptInventory;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			return;
		}
		ptMsg->dwHandled = 0;
		if (nX >= gnUiPanelX && nX <= gnScreenWidth / 2 - 1 && nY >= gnScreenHeight + gnUiPanelY - 479 && nY <= gnScreenHeight + gnUiPanelY - 449)
		{
			if (nX <= gnUiPanelX + 80)
			{
				if (sgatInvTab[0].dwEnabled && sgbInvPage)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(0);
				}
			}
			else if (nX > gnUiPanelX + 80 && nX <= gnUiPanelX + 160)
			{
				if (sgatInvTab[1].dwEnabled && sgbInvPage != 1)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(1);
				}
			}
			else if (nX > gnUiPanelX + 160 && nX <= gnUiPanelX + 240)
			{
				if (sgatInvTab[2].dwEnabled && sgbInvPage != 2)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(2);
				}
			}
			else if (nX > gnUiPanelX + 240 && nX < gnUiPanelX + 320)
			{
				if (sgatInvTab[3].dwEnabled && sgbInvPage != 3)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(3);
				}
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= gnScreenHeight + gnUiPanelY - 109 && nY <= sgtNpcBox.Bottom)
		{
			fActive = FALSE;
			nFound = -1;
			nActive = 0;
			for (i = 0; i < sgnInvPageTabs; i++)
			{
				if (sgatInvTabs[i].dwPressed == 1)
				{
					nActive = i;
					fActive = TRUE;
				}
				if (sgnInvPointX > sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX && sgnInvPointX < sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX + 45 && sgnInv1013db10 > gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 < gnScreenHeight + gnUiPanelY - 65)
					nFound = i;
			}
			if (nFound != -1)
			{
				if (sgatInvTabs[nFound].dwEnabled == 1)
				{
					SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
					if (fActive == 1)
					{
						if (nFound == nActive)
						{
							sgatInvTabs[nFound].dwPressed = 0;
							sgInventoryMode = 1;
							if (UnitGetPlayer() != NULL)
							{
								hInventory = UnitGetPlayer()->ptInventory;
								if (hInventory != NULL && INVENTORYGetCursorItem(hInventory) == NULL)
									CursorSetHeldItem(NULL);
							}
						}
						else
						{
							sgatInvTabs[nFound].dwPressed = 1;
							sgatInvTabs[nActive].dwPressed = 0;
						}
					}
					else
						sgatInvTabs[nFound].dwPressed = 1;
					sgdwInv1013dd28 = 1;
				}
				else
				{
					for (i = 0; i < 4; i++)
						sgatInvTabs[i].dwPressed = 0;
					sgInventoryMode = 1;
					hInventory = UnitGetPlayer()->ptInventory;
					CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
					sgdwInv1013dd28 = 0;
				}
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= sgtNpcBox.Top && nY <= sgtNpcBox.Bottom)
		{
			DWORD dwId;

			if ((sgInventoryMode == 1 || sgInventoryMode == 2) && nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom && UINPCMenuGetActiveId(&dwId))
			{
				ptNpc = UnitGetFromId(dwId, 1);
				if (ptNpc != NULL)
					UIInvClickGridBox(ptNpc, ptNpc->ptInventory, nX, nY, ptMsg->dwWParam, &sgtStoreSlotsInfo, sgbInvPage);
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvNPCTradeOnLButtonUp(_PARAMS *ptMsg)
{
	INVPAGETAB *ptTab;
	WORD wFrame;
	INVENTORY *hInventory;
	DWORD dwKind;
	int nX, nY;
	BOOL fCursor;
	int i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	if (CursorGetHeldItem() != NULL)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgdwInv1013dd28 == 1)
	{
		fCursor = FALSE;
		if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= gnScreenHeight + gnUiPanelY - 109 && nY <= sgtNpcBox.Bottom)
		{
			i = 0; ptTab = sgatInvTabs;
			if (sgnInvPageTabs > 0) while (1)
			{
				if (ptTab->dwEnabled == 1 && sgnInvPointX > sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX && sgnInvPointX < sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX + 45 && sgnInv1013db10 > gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 < gnScreenHeight + gnUiPanelY - 65 && ptTab->dwPressed == 1)
				{
					if (ptTab->dwInventoryMode == 9)
					{
						ptMsg->dwHandled = 1;
						ptMsg->dwResult = 0;
						SMsgBreakHandlerChain(ptMsg);
						sgdwInv1013dd28 = 0;
						hInventory = UnitGetPlayer()->ptInventory;
						if (INVENTORYGetCursorItem(hInventory) == NULL)
							CursorSetHeldItem(NULL);
						UINPCMenuClosePanelAndEnd();
						sgnInvPointX = 0;
						sgnInv1013db10 = 0;
						return;
					}
					sgInventoryMode = ptTab->dwInventoryMode;
#line 8870
					D2ASSERT(sgbNPCMaxPages < MAX_INV_PAGES);
					wFrame = ptTab->wFrame;
					if (wFrame == 14)
					{
						UIInvClearDescAndSelection();
						fCursor = FALSE;
					}
					else if (wFrame == 12)
					{
						UIInvClearDescAndSelection();
						fCursor = FALSE;
					}
					else
					{
						fCursor = TRUE;
						if (wFrame == 18)
						{
							sgdwInv6fbf8ac8 = 1;
							UINPCMenuStartTransaction(UnitGetPlayer(), NULL, TRUE, nX, nY, 0, 1, 1);
							sgdwInv6fbf8ac8 = 0;
						}
						else
						{
							CursorSetBuySell(ptTab->dwCursorFrame, FALSE);
							sgnInv1013dbc8 = i;
							sgdwInv1013dbcc = ptTab->wFrame;
						}
					}
				}
				i++; ptTab++;
				if (i >= sgnInvPageTabs) break;
			}
		}
		if (!fCursor)
		{
			if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 4 || sgInventoryMode == 3)
			{
				hInventory = UnitGetPlayer()->ptInventory;
				if (INVENTORYGetCursorItem(hInventory) == NULL)
				{
					dwKind = CursorGetState();
					if (dwKind == 7 || dwKind == 1 || dwKind == 4)
					{
						hInventory = UnitGetPlayer()->ptInventory;
						CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
					}
				}
			}
			for (i = 0; i < sgnInvPageTabs; i++)
			{
				if (sgatInvTabs[i].dwPressed == 1)
					sgatInvTabs[i].dwPressed = 0;
			}
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dd28 = 0;
	}
	hInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestPointOnBelt(ptMsg) && INVENTORYGetCursorItem(hInventory) == NULL && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		hInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		UINPCMenuClosePanelAndEnd();
	}
}

void __stdcall UIInvTradeOnRButton(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvOnEnterKey(_PARAMS *ptMsg)
{
	if (UIGetStateUnchecked(5) || UINPCMenuTestDialogUp())
		return;
	if (!(ptMsg->dwLParam & 1073741824))
		UIChangeState(5, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvNPCTradeOnBeltKey(_PARAMS *ptMsg)
{
	if ((sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 3 || sgInventoryMode == 4 || sgInventoryMode == 9) && !(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 1;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIInvLeaveNPCPages(void)
{
	UNIT *hNpc;
	DWORD dwNpcId;
	int nX;
	int nY;
	DWORD dwKind;
	INVENTORY *hInventory;
	int nTab;
	int i;

	if (sgInventoryMode != 1 && sgInventoryMode != 2 && sgInventoryMode != 4 && sgInventoryMode != 3)
		return;
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) != NULL)
		return;
	dwKind = CursorGetState();
	if (dwKind != 7 && dwKind != 1 && dwKind != 4)
		return;
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	hInventory = UnitGetPlayer()->ptInventory;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	nTab = sgnInv1013dbc8;
	if (nTab >= 0 && nTab < sgnInvPageTabs && sgatInvTabs[nTab].wString != 10095)
	{
		for (i = 0; i < 4; i++)
			sgatInvTabs[i].dwPressed = sgatInvTabs[i].wFrame == sgdwInv1013dbcc;
		sgInventoryMode = sgatInvTabs[nTab].dwInventoryMode;
		CursorSetBuySell(sgatInvTabs[nTab].dwCursorFrame, FALSE);
	}
	if (!UINPCMenuGetActiveId(&dwNpcId))
		return;
	hNpc = UnitGetFromId(dwNpcId, UNIT_MONSTER);
	if (hNpc == NULL)
		return;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom)
	{
		UIInvSelectGridPlace(hNpc, hNpc->ptInventory, NULL, (DWORD)nX, (DWORD)nY, &sgtStoreSlotsInfo, sgbInvPage);
		sgdwInv100fabe4 = 0;
	}
}

BOOL __stdcall UIInvPassMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall UIInvPassLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall UIInvPassLButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64 && sgdwInv1013dd1c)
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			UIUseItemCancel();
		}
		sgdwInv1013dd1c = 0;
		return TRUE;
	}
	sgdwInv1013dd1c = 0;
	return FALSE;
}

BOOL __fastcall UIInvPressCloseButton(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return TRUE;
	}
	return FALSE;
}

void __fastcall UIInvLoadNPCTradePictures(void)
{
	char szPath[260];

	if (sghInv1013dbac == NULL)
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\buyselltabs", "DATA\\GLOBAL");
		sghInv1013dbac = ArchiveLoadCel(szPath, 0);
	}
	if (sghInv1013dbb0 == NULL)
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\miniconvert", "DATA\\GLOBAL");
		sghInv1013dbb0 = ArchiveLoadCel(szPath, 0);
	}
	if (sghInv6fbf8ab8 == NULL && FogIsExpansion() && GameIsExpansion())
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\invchar6tab", "DATA\\GLOBAL");
		sghInv6fbf8ab8 = ArchiveLoadCel(szPath, 0);
	}
}

void __fastcall UIInvUnloadTradePictures(void)
{
	if (sghInv6fbf69fc != NULL)
	{
		ArchiveFreeCel(sghInv6fbf69fc);
		sghInv6fbf69fc = NULL;
	}
	if (sghInv1013dbac != NULL)
	{
		ArchiveFreeCel(sghInv1013dbac);
		sghInv1013dbac = NULL;
	}
	if (sghInv1013dbb0 != NULL)
	{
		ArchiveFreeCel(sghInv1013dbb0);
		sghInv1013dbb0 = NULL;
	}
	if (GameIsExpansion() && sghInv6fbf8ab8 != NULL)
	{
		ArchiveFreeCel(sghInv6fbf8ab8);
		sghInv6fbf8ab8 = NULL;
	}
}

void __fastcall UIInvOpenTrade(BOOL fTrade)
{
	char szPath[260];

	if (sgdwInv1013dcac || sgdwInv1013dcb0)
		SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
	sgdwInv1013dcac = 0;
	sgdwInv1013dcb0 = 0;
	sgdwInv1013dcc8 = 0;
	if (fTrade)
	{
		sgdwInv1013dae0 = 0;
		sgInventoryMode = 11;
		ScrollSetSplit(3);
		if (sghInv6fbf69fc == NULL)
		{
			SStrPrintf(szPath, 260, "%s\\ui\\panel\\trade", "DATA\\GLOBAL");
			sghInv6fbf69fc = ArchiveLoadCel(szPath, 0);
		}
	}
	else
	{
		sgInventoryMode = 10;
		ScrollSetSplit(0);
	}
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcb4 = 0;
	sgdwInv1013dcb8 = 0;
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcc0 = 0;
}

void __stdcall UIInvTradeOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 11)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	if (nX > sgtTrade2Cells.Left && nX < sgtTrade2Cells.Right && nY >= sgtTrade2Cells.Top && nY <= sgtTrade2Cells.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	if (nX > sgtInvTrade1Grid.Left && nX < sgtInvTrade1Grid.Right && nY >= sgtInvTrade1Grid.Top && nY <= sgtInvTrade1Grid.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	UIInvClearDescAndSelection();
	D2WinFontSetHoverText(NULL, -1, -1, 0, 0);
}

void __stdcall UIInvTradeOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 11)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
		return;
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	if (nX > sgtTrade2Cells.Left && nX < sgtTrade2Cells.Right && nY >= sgtTrade2Cells.Top && nY <= sgtTrade2Cells.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) != NULL)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcb8 = 0;
		UITradeWithdrawAccept();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 223 && nX < gnUiPanelX + 255 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dcbc = 1;
		if (sgdwInv1013dcb4 == 1)
		{
			sgdwInv1013dcb4 = 0;
			UITradeWithdrawAccept();
		}
		else
		{
			sgdwInv1013dcb4 = 1;
			sgdwInv1013dd28 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 307 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dcc0 = 1;
		sgdwInv1013dcb8 = 1;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcb8 = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
	}
	else if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcb8 = 0;
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcc0 = 0;
}

void __stdcall UIInvTradeOnLButtonUp(_PARAMS *ptMsg)
{
	INVENTORY *hInventory;
	int nX, nY;
	UNIT *ptPlayer;

	if (sgInventoryMode != 11)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	ptPlayer = UnitGetPlayer();
	hInventory = ptPlayer->ptInventory;
	if (!UIPanelTestPointOnBelt(ptMsg) && INVENTORYGetCursorItem(hInventory) == NULL && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UITradeGiveUp();
		return;
	}
	if (nX <= sgtTrade2Cells.Left || nX >= sgtTrade2Cells.Right || nY < sgtTrade2Cells.Top || nY > sgtTrade2Cells.Bottom)
	{
		if (nX > gnUiPanelX + 223 && nX < gnUiPanelX + 255 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
		{
			if (sgdwInv1013dcb4 && sgdwInv1013dcbc)
				UITradeAccept(0);
			sgdwInv1013dd28 = 0;
			sgdwInv1013dcbc = 0;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 307 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
		{
			if (sgdwInv1013dcb8 && sgdwInv1013dcc0)
			{
				UITradeGiveUp();
				sgdwInv1013dcb8 = 0;
			}
			sgdwInv1013dcc0 = 0;
			sgdwInv1013dd28 = 0;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcb4 = 0;
			sgdwInv1013dd28 = 0;
			sgdwInv1013dcb8 = 0;
			return;
		}
		if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
			UICreateNumberBox(2);
		if (sgdwInv1013dd28)
		{
			sgdwInv1013dd28 = 0;
			if (sgdwInv1013dcbc)
			{
				if (sgdwInv1013dcb4 == 1)
				{
					sgdwInv1013dcb4 = 0;
					UITradeWithdrawAccept();
				}
			}
			else if (sgdwInv1013dcc0 && sgdwInv1013dcb8)
				sgdwInv1013dcb8 = 0;
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcc0 = 0;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (sgdwInv1013dcb4)
		UITradeWithdrawAccept();
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcb8 = 0;
	sgdwInv1013dcb4 = 0;
}

void __stdcall UIInvTradeAnswerMessage(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 11)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvTradeOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 11)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (!UIGetStateUnchecked(5))
		UITradeGiveUp();
}

void __fastcall UIInvSetTradeStates(DWORD dwMine, DWORD dwTheirs)
{
	if ((sgdwInv1013dcac || sgdwInv1013dcb0) && (!dwMine || !dwTheirs))
		SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
	else if ((!sgdwInv1013dcac && dwMine) || (dwTheirs && !sgdwInv1013dcb0))
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	sgdwInv1013dcac = dwMine;
	sgdwInv1013dcb0 = dwTheirs;
}

BOOL __fastcall UIInvTestNPCTradeMode(void)
{
	if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 3)
		return TRUE;
	return FALSE;
}

BOOL __fastcall UIInvTestRepairMode(void)
{
	return sgInventoryMode == 4;
}

DWORD __fastcall UIInvGetUnused6fbf8ac8(void)
{
	return sgdwInv6fbf8ac8;
}

void __fastcall UIInvCloseGoldPrompt(void)
{
	sgdwInv1013dcc4 = 0;
	if (sgInventoryMode == 13)
		sgInventoryMode = 12;
}

DWORD __fastcall UIInvOpenGoldPrompt(int nKind)
{
	sgdwInv1013dcc4 = 1;
	if (sgInventoryMode == 13)
		sgInventoryMode = 12;
	return UIChangeState(5, 1, 0);
}

void __fastcall UIInvSetMouseMoveActive(DWORD dwValue)
{
	sgdwInv100fabe0 = dwValue;
	if (dwValue)
		return;
	sgdwInvPlace = 0;
	sgnInvTextX = -1;
	sgnInvTextY = -1;
	sgnInvTextLowX = -1;
	sgnInvTextLowY = -1;
	sgnInvPlaceX = -1;
	sgnInvPlaceY = -1;
	sgdwInv1013db6c = 0;
	sghSelItem = NULL;
	sghInv1013db7c = NULL;
}

void __stdcall UIInvBankOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 12 && sgInventoryMode != 13)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom) || (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)))
		fIn = TRUE;
	if (!fIn)
	{
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		D2WinFontSetHoverText(0, -1, -1, 0, 0);
		return;
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvBankOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 12 && sgInventoryMode != 13)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if ((!UIPanelTestBeltHasUpperRows() || !UIPanelTestPointOnBelt(ptMsg)) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (GameIsExpansion() ? (nY >= gnScreenHeight + gnUiPanelY - 455 && nY <= gnScreenHeight + gnUiPanelY - 438 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150) : (nY >= gnScreenHeight + gnUiPanelY - 259 && nY <= gnScreenHeight + gnUiPanelY - 242 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150))
	{
		sgdwInv1013dccc = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > INV_BANK_BUTTON_X && nX < INV_BANK_BUTTON_X + 40 && nY > INV_BANK_BUTTON_Y - 35 && nY < INV_BANK_BUTTON_Y + 5)
	{
		sgdwInv1013dcd4 = 1;
		sgdwInv1013dcd0 = 1;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dccc = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (GameIsExpansion() ? (nY >= gnScreenHeight + gnUiPanelY - 455 && nY <= gnScreenHeight + gnUiPanelY - 438 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150) : (nY >= gnScreenHeight + gnUiPanelY - 259 && nY <= gnScreenHeight + gnUiPanelY - 242 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150))
	{
		sgdwInv1013dccc = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (GameIsExpansion() ? (nX >= sgtInvBigBankRect.Left && nX < sgtInvBigBankRect.Right && nY >= 0 && nY <= sgtInvBigBankRect.Bottom) : (nX >= sgtBankFrameInfo.Left && nX < sgtBankFrameInfo.Right && nY >= 0 && nY <= sgtBankFrameInfo.Bottom))
	{
		sgdwInv1013dccc = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		sgdwInv1013dcd4 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	UIInvTakeOutsideClick(FALSE, nX, nY, ptMsg);
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcd4 = 0;
}

void __stdcall UIInvBankOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX, nY;
	INVENTORY *hInventory;

	if (sgInventoryMode != 12 && sgInventoryMode != 13)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	hInventory = ptPlayer->ptInventory;
	if ((!UIPanelTestBeltHasUpperRows() || !UIPanelTestPointOnBelt(ptMsg)) && INVENTORYGetCursorItem(hInventory) == NULL && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UIChangeState(25, 1, 0);
		return;
	}
	if (nX > INV_BANK_BUTTON_X && nX < INV_BANK_BUTTON_X + 40 && nY > INV_BANK_BUTTON_Y - 35 && nY < INV_BANK_BUTTON_Y + 5)
	{
		if (sgdwInv1013dcd0)
		{
			sgdwInv1013dcd0 = 0;
			UIChangeState(25, 1, 0);
			MsgSendCommandThreeWords(79, 18, 0, 0);
		}
		sgdwInv1013dcd4 = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwInv1013dcd0 = 0;
	sgdwInv1013dcd4 = 0;
	if (!UIPanelTestBeltHasUpperRows() && INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
		UICreateNumberBox(3);
	if ((GameIsExpansion() ? (nY >= gnScreenHeight + gnUiPanelY - 455 && nY <= gnScreenHeight + gnUiPanelY - 438 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150) : (nY >= gnScreenHeight + gnUiPanelY - 259 && nY <= gnScreenHeight + gnUiPanelY - 242 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150)) && !sgdwInv1013dcc4)
		UICreateNumberBox(4);
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	sgdwInv1013dccc = 0;
	sgdwInv1013dcc8 = 0;
	if (sgdwInv1013dd28)
	{
		sgdwInv1013dd28 = 0;
		if (sgdwInv1013dcbc)
		{
			if (sgdwInv1013dcb4 == 1)
				sgdwInv1013dcb4 = 0;
		}
		else if (sgdwInv1013dcd4 && sgdwInv1013dcd0)
			sgdwInv1013dcd0 = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcd0 = 0;
	sgdwInv1013dcb4 = 0;
}

void __stdcall UIInvBankNothing(_PARAMS *ptMsg)
{
}

void __stdcall UIInvBankOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 12)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (UIGetStateUnchecked(5))
		return;
	UIChangeState(25, 1, 0);
	MsgSendCommandThreeWords(79, 18, 0, 0);
	UIInvClearDescAndSelection();
}

void __stdcall UIInvOnBeltKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvOnWeaponSwapKey(_PARAMS *ptMsg)
{
	if (!GameIsExpansion())
		return;
	if (!(ptMsg->dwLParam & 1073741824) && !UIGetStateUnchecked(5))
		UIInvSwapWeapons();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __fastcall UIInvFindStash(UNIT *ptUnit);

void __fastcall UIInvOpenBank(void)
{
	if (!UIChangeState(25, 0, 0))
		return;
	sgfInvCubeFromStash = FALSE;
	UnitWalkObjects(UIInvFindStash);
	sgInventoryMode = 12;
	GameButtonsRelease();
	sgdwInv1013dcc8 = 0;
	sgdwInv1013dccc = 0;
	sgdwInv1013dcd0 = 0;
	sgdwInv1013dcd4 = 0;
}

static void __fastcall UIInvFindStash(UNIT *ptUnit)
{
	GAMEROOM *hRoom;
	GAMEROOM *hPlayerRoom;

	if (UnitGetClass(ptUnit) != 267)
		return;
	hRoom = UnitGetPathRoom(ptUnit);
	if (hRoom == NULL)
		return;
	hPlayerRoom = UnitGetPathRoom(UnitGetPlayer());
	if (hPlayerRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hPlayerRoom)) != DrlgGetActNum(DungeonRoomGetLevelId(hRoom)))
		return;
	sgdwInvStashId = UnitGetId(ptUnit);
}

void __fastcall UIInvLoadBankPicture(void)
{
	char szPath[260];

	sgdwInv1013d9f8 = 0;
	if (sghInv1013dbb4 != NULL)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\panel\\bank", "DATA\\GLOBAL");
	sghInv1013dbb4 = ArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\TradeStash", "DATA\\GLOBAL");
		sghInvBankTabs = ArchiveLoadCel(szPath, 0);
	}
}

void __fastcall UIInvCloseBank(void)
{
	if (sgInventoryMode == 12 || sgInventoryMode == 13)
	{
		sgInventoryMode = 0;
		UIChangeState(25, 1, 0);
		MsgSendCommandThreeWords(79, 18, 0, 0);
	}
	if (sghInv1013dbb4 != NULL)
	{
		ArchiveFreeCel(sghInv1013dbb4);
		sghInv1013dbb4 = NULL;
	}
	if (sghInvBankTabs != NULL)
	{
		ArchiveFreeCel(sghInvBankTabs);
		sghInvBankTabs = NULL;
	}
}

void __fastcall UIInvCloseBankQuiet(void)
{
	if (sgInventoryMode == 12 || sgInventoryMode == 13)
	{
		sgInventoryMode = 0;
		UIChangeState(25, 1, 0);
	}
	if (sghInv1013dbb4 != NULL)
	{
		ArchiveFreeCel(sghInv1013dbb4);
		sghInv1013dbb4 = NULL;
	}
	if (sghInvBankTabs != NULL)
	{
		ArchiveFreeCel(sghInvBankTabs);
		sghInvBankTabs = NULL;
	}
}

static __inline void UIInvSendCloseCube(void)
{
	sgdwInv1013db98 = 0;
	UIChangeState(26, 1, 0);
	if (!sgfInvCubeClosed)
	{
		MsgSendCommandThreeWords(79, 23, 0, 0);
		sgfInvCubeClosed = TRUE;
	}
	if (sgfInvCubeFromStash)
	{
		if (UnitGetFromId(sgdwInvStashId, UNIT_OBJECT) != NULL)
			UnitModeSendActionOnUnit(UNIT_OBJECT, sgdwInvStashId);
		sgfInvCubeFromStash = FALSE;
	}
}

void __stdcall UIInvCubeOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 14)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom) || (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom))
		fIn = TRUE;
	if (!fIn)
	{
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		D2WinFontSetHoverText(0, -1, -1, 0, 0);
		return;
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvCubeOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 14)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 315 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		sgdwInv1013dcdc = 1;
		sgdwInv1013dcd8 = 1;
		sgdwInv1013dce4 = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 144 && nX < gnUiPanelX + 184 && nY > gnScreenHeight + gnUiPanelY - 223 && nY < gnScreenHeight + gnUiPanelY - 183)
	{
		sgdwInv1013dcdc = 0;
		sgdwInv1013dcd8 = 0;
		if (CursorGetHeldItem() == NULL)
		{
			sgdwInv1013dce4 = 1;
			sgdwInv1013dce0 = 1;
			sgdwInv1013dd28 = 1;
			ptMsg->dwHandled = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dcdc = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dce4 = 0;
		return;
	}
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dce0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtInvCubeRectTxt.Left && nX < sgtInvCubeRectTxt.Right && nY >= 0 && nY <= sgtInvCubeRectTxt.Bottom)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dcdc = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dce4 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	UIInvTakeOutsideClick(ptMsg->dwHandled, nX, nY, ptMsg);
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcdc = 0;
	sgdwInv1013dce4 = 0;
}

void __stdcall UIInvCubeOnLButtonUp(_PARAMS *ptMsg)
{
	INVENTORY *hInventory;
	int nX, nY;
	UNIT *ptPlayer;

	if (sgInventoryMode != 14)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	hInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && INVENTORYGetCursorItem(hInventory) == NULL && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UIChangeState(26, 1, 0);
		return;
	}
	if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 315 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		if (sgdwInv1013dcd8)
		{
			sgdwInv1013dcd8 = 0;
			UIInvSendCloseCube();
		}
		sgdwInv1013dcdc = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	else if (nX > gnUiPanelX + 144 && nX < gnUiPanelX + 184 && nY > gnScreenHeight + gnUiPanelY - 223 && nY < gnScreenHeight + gnUiPanelY - 183)
	{
		if (sgdwInv1013dce0)
		{
			sgdwInv1013dce0 = 0;
			MsgSendCommandThreeWords(79, 24, 0, 0);
		}
		sgdwInv1013dce4 = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	else
	{
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dcdc = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dce4 = 0;
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcdc = 0;
			sgdwInv1013dce4 = 0;
			return;
		}
		if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) == NULL && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
			UICreateNumberBox(1);
		sgdwInv1013dcc8 = 0;
		if (sgdwInv1013dd28)
		{
			sgdwInv1013dd28 = 0;
			if (sgdwInv1013dcbc)
			{
				if (sgdwInv1013dcb4)
					sgdwInv1013dcb4 = 0;
			}
			else if (sgdwInv1013dcdc)
			{
				if (sgdwInv1013dcd8)
					sgdwInv1013dcd8 = 0;
			}
			else if (sgdwInv1013dce4 && sgdwInv1013dce0)
				sgdwInv1013dce0 = 0;
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcdc = 0;
			sgdwInv1013dce4 = 0;
		}
		else
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			sgdwInv1013dd28 = 0;
			sgdwInv1013dcd8 = 0;
			sgdwInv1013dce0 = 0;
			sgdwInv1013dcb4 = 0;
			return;
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvCubeAnswerMessage(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 14)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvCubeOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 14)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (!UIGetState(1))
		UIInvClearDescAndSelection();
	if (UIGetStateUnchecked(5))
		return;
	UIInvSendCloseCube();
}

void __fastcall UIInvOpenCube(void)
{
	if (!UIChangeState(26, 0, 0))
		return;
	sgfInvCubeClosed = FALSE;
	sgInventoryMode = 14;
	GameButtonsRelease();
	sgdwInv1013dcc8 = 0;
	sgdwInv1013dcd8 = 0;
	sgdwInv1013dcdc = 0;
	sgdwInv1013dce0 = 0;
	sgdwInv1013dce4 = 0;
}

void __fastcall UIInvLoadCubePicture(void)
{
	char szPath[260];

	sgdwInv1013d9f8 = 0;
	if (sghInv1013dbb8 != NULL)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\panel\\supertransmogrifier", "DATA\\GLOBAL");
	sghInv1013dbb8 = ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInvCloseCube(void)
{
	if (sgInventoryMode == 14)
	{
		sgInventoryMode = 0;
		UIInvSendCloseCube();
	}
	if (sghInv1013dbb8 != NULL)
	{
		ArchiveFreeCel(sghInv1013dbb8);
		sghInv1013dbb8 = NULL;
	}
}

void __fastcall UIInvStartCubeAnimation(DWORD dwCode)
{
	char szPath[260];
	QUESTBITARRAY *dwQuests;

	dwQuests = UINPCMenuGetFirstQuestRecord();
	if (dwCode == 544502632)
	{
		if (!dwQuests || StepTestGridBit(dwQuests, 10, 11))
			return;
		QuestRecordSetBit(dwQuests, 10, 11);
	}
	else if (dwCode == 540173937)
	{
		if (!dwQuests || StepTestGridBit(dwQuests, 18, 11))
			return;
		QuestRecordSetBit(dwQuests, 18, 11);
	}
	sgdwInv1013db98 = 1;
	sgdwInv1013db9c = 0;
	sgdwInv1013dba0 = GetTickCount();
	if (sghInv1013dba4 != NULL)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\menu\\horadric", "DATA\\GLOBAL");
	sghInv1013dba4 = ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInvStopCubeAnimation(void)
{
	if (sghInv1013dba4 != NULL)
	{
		ArchiveFreeCel(sghInv1013dba4);
		sghInv1013dba4 = NULL;
	}
	sgdwInv1013db98 = 0;
	sgdwInv1013db9c = 0;
	sgdwInv1013dba0 = 0;
}

void __fastcall UIInvRestoreNPCModeNotify(void)
{
	SCMD_53 tCmd;

	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
	tCmd.bCmd = 90;
	tCmd.bColor = 1;
	tCmd.dwArg = 0;
	tCmd.bKind = 14;
	UITextShowEventMessage(&tCmd);
}

void __fastcall UIInvClearOpeningFlag(void)
{
	sgdwInv1013d9f8 = 0;
}

BOOL __fastcall UIInvTestItemSelected(void)
{
	return sghSelItem != NULL;
}

static __inline UNIT *UIInvGetCursorItem(void)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer != NULL)
		return (UNIT *)INVENTORYGetCursorItem(ptPlayer->ptInventory);
	return NULL;
}

void __fastcall UIInvClearModeAndPoint(void)
{
	sgdwInv1013dd28 = 0;
	sgInventoryMode = 0;
	sgnInvPointX = 0;
	sgnInv1013db10 = 0;
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer != NULL)
	{
		if (INVENTORYGetCursorItem(ptPlayer->ptInventory) == NULL)
			CursorSetHeldItem(NULL);
	}
	else
		CursorSetHeldItem(NULL);
}

void __fastcall UIInvSetTradeHold(void)
{
	sgdwInvTradeHold = 1;
}

void __fastcall UIInvClearTradeHold(void)
{
	sgdwInvTradeHold = 0;
}

void __fastcall UIInvToggleWeaponTab(void)
{
	if (FogIsExpansion() && GameIsExpansion())
		sgnInvWeaponTab = !sgnInvWeaponTab;
}

void __fastcall UIInvSwapWeapons(void)
{
	INVENTORY *hInventory;
	UNIT *ptItem;

	if (FogIsExpansion() && GameIsExpansion())
	{
		SoundInstCreateOrReuse(1, 0, 0, 0, 0);
		MsgSendCommand(96);
		hInventory = UnitGetPlayer()->ptInventory;
		ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
		if (ptItem != NULL)
			ItemCreateStatList(ptItem);
		ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
		if (ptItem != NULL)
			ItemCreateStatList(ptItem);
	}
}

static BOOL __fastcall UIInvTestHirelingItem(UNIT *ptHire, UNIT *ptItem, BOOL *pfFits)
{
	BOOL fFits;

	*pfFits = FALSE;
	if (!GameIsExpansion())
		return FALSE;
	fFits = FALSE;
#line 12274
	if (!ITEMSDataTestFlags(ptItem, 16))
		return FALSE;
#line 12277
	if (ITEMSDataTestFlags(ptItem, 256))
		return FALSE;
	if (ITEMSIsA(ptItem, 3) || ITEMSIsA(ptItem, 37))
		*pfFits = fFits = TRUE;
	switch ((int)RosterPetsGetClass(UnitGetId(ptHire)))
	{
	case 271:
		if (ITEMSIsA(ptItem, 27))
			*pfFits = fFits = TRUE;
		break;
	case 338:
		if (ITEMSIsA(ptItem, 33) || ITEMSIsA(ptItem, 34))
			*pfFits = fFits = TRUE;
		break;
	case 359:
		if (ITEMSIsA(ptItem, 2))
			*pfFits = fFits = TRUE;
		if (ITEMSIsA(ptItem, 30) && !ITEMSGetTypeTwoHanded(ptItem))
			*pfFits = fFits = TRUE;
		break;
	case 560:
		if (ITEMSIsA(ptItem, 28) && !ITEMSGetTypeTwoHanded(ptItem))
			*pfFits = fFits = TRUE;
		if (ITEMSIsA(ptItem, 71))
			*pfFits = fFits = TRUE;
		break;
	case 561:
		if (ITEMSIsA(ptItem, 30))
			*pfFits = fFits = TRUE;
		if (ITEMSIsA(ptItem, 71))
			*pfFits = fFits = TRUE;
		break;
	}
	if (fFits && !ITEMSTestFitsInventorySpace(ptItem, ptHire, 0, 0, 0, 0))
		fFits = FALSE;
	return fFits;
}

static BOOL UIInvCursorInBox(int nLeft, int nTop, int nRight, int nBottom)
{
	int nX, nY;

	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	return nX >= nLeft && nX <= nRight && nY >= nTop && nY <= nBottom;
}

void __fastcall UIInvDrawHirelingPlace(UNIT *ptHire)
{
	UNIT *ptCursor;
	BOOL fFits;
	int nLoc;
	BYTE bWidth;
	BYTE bHeight;

	ptCursor = (UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory);
	if (ptCursor == NULL)
		return;
	for (nLoc = 0; nLoc < 11; nLoc++)
	{
		if (sgatInvHireBodyLocs[nLoc].Left <= 0 || !UIInvCursorInBox(sgatInvHireBodyLocs[nLoc].Left, sgatInvHireBodyLocs[nLoc].Top, sgatInvHireBodyLocs[nLoc].Right, sgatInvHireBodyLocs[nLoc].Bottom))
			continue;
		ITEMSGetItemDimensions(ptCursor, &bWidth, &bHeight);
		fFits = FALSE;
		if (ITEMSTestTypeBodyLocEqual(ptCursor, nLoc) && UIInvTestHirelingItem(ptHire, ptCursor, &fFits) && ITEMSTestFitsInventorySpace(ptCursor, ptHire, 0, 0, 0, 0))
			INV_BOX_LOC(&sgatInvHireBodyLocs[nLoc], sgabInvDrawColors[1]);
		else
			INV_BOX_LOC(&sgatInvHireBodyLocs[nLoc], sgabInvDrawColors[0]);
	}
}

struct INVHIREELEMENT
{
	int nMinStat;
	int nMaxStat;
	int nColor;
};

static void __fastcall UIInvDrawHirelingStats(UNIT *ptHire)
{
	char szText[128];
	DWORD nRow;
	DIFFICULTYLEVELSTXT *ptDifficulty;
	UNIT *ptWeapon;
	DWORD dwFont;
	int nColor;
	int nValue;
	int nBase;
	int nWidth;
	int nHeight;
	int nMax;
	int nLeft;
	int nRight;
	int nY;
	int nBonus;
	int nLimit;
	int nMinPercent;
	int nMaxPercent;
	int nDamage;
	int nPart;
	int nPartMax;
	int i;

	if (ptHire == NULL)
		return;
	dwFont = D2WinFontSet(0);
	for (nRow = 0; nRow < 12; nRow++)
	{
		nColor = 0;
		Unicode wszText[128];
		nValue = StatsUnitGetValue(ptHire, sgatInvHireStats[nRow].nStat, 0);
		nBase = StatsUnitGetBaseValue(ptHire, sgatInvHireStats[nRow].nStat, 0);
		if (nValue > nBase)
			nColor = 3;
		else if (nValue < nBase)
			nColor = 1;
		nLeft = sgatInvHireStats[nRow].nLeft + gnUiPanelX;
		nRight = sgatInvHireStats[nRow].nRight + gnUiPanelX;
		nY = sgatInvHireStats[nRow].nY - gnUiPanelY - 2;
		switch (sgatInvHireStats[nRow].nStat)
		{
		case 6:
			nMax = StatsUnitCalcMaxHp(ptHire) >> 8;
			nValue = (int)(RosterPetsGetLife(UnitGetId(ptHire)) * nMax) / 100;
			if (!UnitIsDead(ptHire) && nValue < 0)
				nValue = 1;
			SStrPrintf(szText, 128, "%d / %d", nValue, nMax);
			Unicode::toUnicode(wszText, szText, 128);
			if ((int)StatsUnitGetBaseValue(ptHire, 7, 0) >> 8 < nMax)
				nColor = 3;
			break;
		case 21:
		{
			ptWeapon = NULL;
			nDamage = 0;
			nBonus = StatsUnitGetValue(ptHire, 25, 0);
			nMinPercent = StatsUnitGetValue(ptHire, 18, 0);
			nMaxPercent = StatsUnitGetValue(ptHire, 17, 0);
			if (nMinPercent + nBonus > 0)
				nColor = 3;
			else if (nMinPercent + nBonus < 0)
				nColor = 1;
			if (ptHire->ptInventory != NULL)
				ptWeapon = (UNIT *)INVENTORYGetLocSlot(ptHire->ptInventory, 4);
			nMax = StatsUnitGetValue(ptHire, 22, 0);
			if (ptWeapon != NULL)
			{
				if (ITEMSGetTypeTwoHanded(ptWeapon))
				{
					nValue -= StatsUnitGetValue(ptWeapon, 21, 0);
					nMax -= StatsUnitGetValue(ptWeapon, 22, 0);
					nValue += StatsUnitGetValue(ptHire, 23, 0);
					nMax += StatsUnitGetValue(ptHire, 24, 0);
				}
				nPart = (short)ITEMSGetTypeStrBonus(ptWeapon);
				if (nPart)
					nBonus += StatsUnitGetValue(ptHire, 0, 0) * nPart / 100;
				nPart = (short)ITEMSGetTypeDexBonus(ptWeapon);
				if (nPart)
					nBonus += StatsUnitGetValue(ptHire, 2, 0) * nPart / 100;
				nBonus += SkillsGetItemSkillValueAny(ptHire, ptWeapon, 0, 1);
				nDamage = (int)StatsGetTotalValue(ptWeapon, 111, 0);
			}
			else if (UnitGetClass(ptHire) == 271)
				nBonus += StatsUnitGetValue(ptHire, 2, 0);
			else
				nBonus += StatsUnitGetValue(ptHire, 0, 0);
			if (nBonus <= -90)
				nBonus = -90;
			nValue = (nMinPercent + nBonus + 100) * nValue / 100 + nDamage;
			nMax = (nMaxPercent + nBonus + 100) * nMax / 100 + nDamage;
			INVHIREELEMENT atElements[4] = { { 48, 49, 1 }, { 50, 51, 9 }, { 52, 53, 3 }, { 54, 55, 3 } };

			for (i = 0; i < 4; i++)
			{
				nPart = StatsUnitGetValue(ptHire, atElements[i].nMinStat, 0);
				nPartMax = StatsUnitGetValue(ptHire, atElements[i].nMaxStat, 0);
				if (nPart || nPartMax)
					nColor = atElements[i].nColor;
				nValue += nPart;
				nMax += nPartMax;
			}
			nPart = StatsUnitGetValue(ptHire, 57, 0);
			nPartMax = StatsUnitGetValue(ptHire, 58, 0);
			if (nPart || nPartMax)
			{
				int nLength = StatsUnitGetValue(ptHire, 101, 0);

				if (nLength <= 0)
				{
					int nCount = StatsUnitGetValue(ptHire, 326, 0);

					if (nCount < 1)
						nCount = 1;
					nLength = (int)StatsUnitGetValue(ptHire, 59, 0) / nCount;
				}
				nColor = 2;
				nValue += nLength * nPart >> 8;
				nMax += nLength * nPartMax >> 8;
			}
			SStrPrintf(szText, 128, "%d-%d", nValue, nMax);
			Unicode::toUnicode(wszText, szText, 128);
			break;
		}
		case 31:
			nValue = UnitCalcArmorClassWithBonus(ptHire);
			if (StatsUnitTestArmorClassRaised(ptHire))
				nColor = 3;
			StrFormatInt(wszText, nValue, 128);
			break;
		case 39:
		case 41:
		case 43:
		case 45:
			ptDifficulty = (DIFFICULTYLEVELSTXT *)DataTblsGetDifficultyLevel(GameGetDifficulty());
			nBonus = 0;
			switch (sgatInvHireStats[nRow].nStat)
			{
			case 39:
				if (StatsUnitTestFireResistRaised(ptHire))
					nColor = 3;
				if (StatsUnitTestFireResistLowered(ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 40, 0);
				break;
			case 41:
				if (StatsUnitTestLightResistRaised(ptHire))
					nColor = 3;
				if (StatsUnitTestLightResistLowered(ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 42, 0);
				break;
			case 43:
				if (StatsUnitTestColdResistRaised(ptHire))
					nColor = 3;
				if (StatsUnitTestColdResistLowered(ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 44, 0);
				break;
			case 45:
				if (StatsUnitTestPoisonResistRaised(ptHire))
					nColor = 3;
				if (StatsUnitTestPoisonResistLowered(ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 46, 0);
				break;
			}
			if (GameIsExpansion())
				nValue += ptDifficulty->ResistPenalty;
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
			nLimit = nBonus + 75 < 95 ? nBonus + 75 : 95;
			nValue = ClientMin(ClientMax(nValue, -100), nLimit);
			if (nValue >= nLimit)
			{
				nValue = nLimit;
				nColor = 4;
			}
			else if (nValue < 0)
				nColor = 1;
			StrFormatInt(wszText, nValue, 128);
			break;
		default:
			StrFormatInt(wszText, nValue, 128);
			break;
		}
		D2WinFontSet(0);
		nWidth = 0;
		nHeight = 0;
		D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
		if (sgatInvHireStats[nRow].nMaxWidth && nWidth > sgatInvHireStats[nRow].nMaxWidth)
		{
			D2WinFontSet(6);
			nY++;
		}
		if (!sgatInvHireStats[nRow].nLeft)
			D2WinFontDrawText(wszText, nRight - D2WinFontGetTextWidth(wszText), nY, nColor, 0);
		else if (!sgatInvHireStats[nRow].nRight)
			D2WinFontDrawText(wszText, nLeft, nY, nColor, 0);
		else
			UICharDrawTextCentered(nLeft, nY, nRight, wszText, nColor);
	}
	D2WinFontSet(dwFont);
}

#define INV_DRAW_HIRE_PIC(nLoc, nPic, nPicFrame, nPos) \
	do { \
		tCelContext.hCelFile = sgahInvPics[nPic]; \
		tCelContext.dwFrame = (nPicFrame); \
		D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[nLoc].Left + sgatInvBodyPicPos[nPos].nX, sgatInvHireBodyLocs[nLoc].Bottom + sgatInvBodyPicPos[nPos].nY, -1, 5, 0); \
	} while (0)

static void __fastcall UIInvDrawHirelingPictures(UNIT *ptHire)
{
	D2CELCONTEXT tCelContext;
	INVENTORY *hInventory;
	UNIT *ptRight;
	UNIT *ptLeft;
	BOOL fTwoHanded;

	hInventory = ptHire->ptInventory;
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (hInventory == NULL || INVENTORYGetLocSlot(hInventory, 3) == NULL)
		INV_DRAW_HIRE_PIC(3, 0, 0, 0);
	if (hInventory == NULL || INVENTORYGetLocSlot(hInventory, 1) == NULL)
		INV_DRAW_HIRE_PIC(1, 3, 1, 3);
	ptRight = hInventory ? (UNIT *)INVENTORYGetLocSlot(hInventory, 4) : NULL;
	ptLeft = hInventory ? (UNIT *)INVENTORYGetLocSlot(hInventory, 5) : NULL;
	fTwoHanded = hInventory ? INVENTORYTestCanEquipSlot(ptHire, hInventory) == 2 : FALSE;
	if (ptLeft == NULL)
	{
		tCelContext.hCelFile = sgahInvPics[5];
		tCelContext.dwFrame = 0;
		if (ptRight != NULL)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[5].Left + sgatInvBodyPicPos[9].nX, sgatInvHireBodyLocs[5].Bottom + sgatInvBodyPicPos[9].nY, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[5].Left + sgatInvBodyPicPos[9].nX, sgatInvHireBodyLocs[5].Bottom + sgatInvBodyPicPos[9].nY, -1, 5, 0);
	}
	if (ptRight == NULL)
	{
		tCelContext.hCelFile = sgahInvPics[5];
		tCelContext.dwFrame = 0;
		if (ptLeft != NULL)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[4].Left + sgatInvBodyPicPos[8].nX, sgatInvHireBodyLocs[4].Bottom + sgatInvBodyPicPos[8].nY, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[4].Left + sgatInvBodyPicPos[8].nX, sgatInvHireBodyLocs[4].Bottom + sgatInvBodyPicPos[8].nY, -1, 5, 0);
	}
}

static const INVHIRELABEL sgatInvHireLabels[12] =
{
	{ 15, 0, 236, 4058 },
	{ 145, 0, 236, 4057 },
	{ 200, 0, 236, 4059 },
	{ 15, 0, 281, 4060 },
	{ 15, 0, 305, 4062 },
	{ 15, 0, 329, 4061 },
	{ 15, 0, 353, 4064 },
	{ 180, 245, 281, 4071 },
	{ 180, 245, 305, 4072 },
	{ 180, 245, 329, 4073 },
	{ 180, 245, 353, 4074 },
	{ 180, 0, 214, 4068 },
};
extern const int gnInvUnused6fba90f8 = 4;   /* STAND-IN: dead data (1.07 .rdata has a dword 4 behind the hireling label table, in front of LISTBOX's vtables; nothing reads it, meaning and file unknown) */
static __inline UNIT *UIInvGetHireling(void)
{
	DWORD dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);

	if (dwId != (DWORD)-1)
		return UnitGetFromId(dwId, 1);
	return NULL;
}

static void UIInvDrawHirelingName(UNIT *ptHire)
{
	DWORD dwFont;
	Unicode *pwc;

	Unicode wszName[32];
	dwFont = D2WinFontSet(6);
	Unicode::strncpy(wszName, UnitGetName(ptHire), 32);
	wszName[31] = 0;
	pwc = &wszName[31];
	while (D2WinFontGetTextWidth(wszName) > 160)
	{
		pwc--;
		*pwc = 0;
	}
	D2WinFontDrawText(wszName, gnUiPanelX + 15, 214 - gnUiPanelY, 0, 0);
	D2WinFontSet(dwFont);
}

static void UIInvDrawHirelingLabels(void)
{
	DWORD i;
	Unicode *pwszSecond;
	DWORD dwFont;
	int nLeft;
	int nRight;
	int nY;

	dwFont = D2WinFontSet(6);
	for (i = 0; i < 12; i++)
	{
		Unicode wszLabel[100];

		Unicode::strncpy(wszLabel, StrGetStringByIndex(sgatInvHireLabels[i].wString), 99);
		wszLabel[99] = 0;
		nLeft = sgatInvHireLabels[i].nLeft + gnUiPanelX;
		nRight = sgatInvHireLabels[i].nRight + gnUiPanelX;
		nY = sgatInvHireLabels[i].nY - gnUiPanelY;
		if (UICharSplitText(wszLabel, &pwszSecond))
		{
			UICharDrawTextCentered(nLeft, nY - 4, nRight, wszLabel, 0);
			UICharDrawTextCentered(nLeft, nY + 4, nRight, pwszSecond, 0);
		}
		else if (nRight)
			UICharDrawTextCentered(nLeft, nY, nRight, wszLabel, 0);
		else
			D2WinFontDrawText(wszLabel, nLeft, nY, 0, 0);
	}
	D2WinFontSet(dwFont);
}

static void UIInvDrawHirelingItems(UNIT *ptHire)
{
	INVENTORY *hInventory;
	UNIT *ptItem;
	int nLoc;
	int nX;
	int nY;
	BYTE bWidth;
	BYTE bHeight;

	hInventory = ptHire->ptInventory;
	if (hInventory == NULL)
		return;
	for (nLoc = 0; nLoc < 11; nLoc++)
	{
		ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
		if (ptItem == NULL)
			continue;
		ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
		nX = (sgatInvHireBodyLocs[nLoc].Width - bWidth * sgtInvHirelingSlotsInfo.BoxWidth) / 2 + sgatInvHireBodyLocs[nLoc].Left;
		nY = (sgatInvHireBodyLocs[nLoc].Height - bHeight * sgtInvHirelingSlotsInfo.BoxWidth) / 2 + sgatInvHireBodyLocs[nLoc].Top;
		GfxItemDrawInPanel(ptItem, nX, nY);
#line 12430
		if (sghSelItem == ptItem && ITEMSGetTypeHasInv(ptItem) && ITEMSGetTypeGemSockets(ptItem) > 0 && ITEMSDataTestFlags(ptItem, 2048))
			UIInvDrawSockets(ptItem, &sgtInvHirelingSlotsInfo, nX, nY);
	}
}

void __fastcall UIInvDrawHirelingPanel(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptHire;

	if (!GameIsExpansion())
		return;
	ptHire = UIInvGetHireling();
	if (ptHire == NULL)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	UIInvCopyInventoryRows();
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghInvNpcInv;
	tCelContext.dwDirection = 0;
	INV_DRAW_QUARTERS(tCelContext);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (sgdwInv6fbf8d28 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 63, -1, 5, 0);
	UIInvDrawHirelingName(ptHire);
	UIInvDrawHirelingLabels();
	UIInvDrawHirelingStats(ptHire);
	UIInvDrawHirelingPictures(ptHire);
	UIInvDrawHirelingItems(ptHire);
	UIInvDrawHirelingPlace(ptHire);
	UIInvDrawDesc(ptHire, FALSE);
}

void __stdcall UIInvHirelingOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptHire;
	DWORD dwId;

	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	if (dwId == (DWORD)-1)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptHire = UnitGetFromId(dwId, 1);
	if (ptHire == NULL)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptMsg->dwHandled = 0;
	if (!UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
		return;
	if (UIInvCursorInBox(gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 95, gnUiPanelX + 304, gnScreenHeight + gnUiPanelY - 63))
	{
		sgdwInv6fbf8d28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvHirelingOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptHire;
	UNIT *ptCursor;
	UNIT *ptItem;
	DWORD dwId;
	int nLoc;

	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	if (dwId == (DWORD)-1)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptHire = UnitGetFromId(dwId, 1);
	if (ptHire == NULL)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptMsg->dwHandled = 0;
	CursorOnButtonUp(ptMsg);
	sgdwInv6fbf8d28 = 0;
	if (!UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
		return;
	if (UIInvCursorInBox(gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 95, gnUiPanelX + 304, gnScreenHeight + gnUiPanelY - 63))
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		UIChangeState(36, 2, 0);
	}
	else
	{
		ptCursor = (UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory);
		for (nLoc = 0; nLoc < 11; nLoc++)
		{
			if (sgatInvHireBodyLocs[nLoc].Left <= 0 || !UIInvCursorInBox(sgatInvHireBodyLocs[nLoc].Left, sgatInvHireBodyLocs[nLoc].Top, sgatInvHireBodyLocs[nLoc].Right, sgatInvHireBodyLocs[nLoc].Bottom))
				continue;
			if (ptCursor != NULL)
			{
				BOOL fFits = FALSE;

				if (ITEMSTestTypeBodyLocEqual(ptCursor, nLoc) && ITEMSTestFitsInventorySpace(ptCursor, ptHire, 0, 0, 0, 0) && UIInvTestHirelingItem(ptHire, ptCursor, &fFits))
				{
					ItemCreateStatList(ptCursor);
					SoundInstCreateOrReuse(ItemGetSound(ptCursor), NULL, 0, 0, 0);
					MsgSendCommandWord(97, 0);
				}
				else if (ITEMSTestTypeBodyLocEqual(ptCursor, nLoc) && UIInvTestHirelingItem(ptHire, ptCursor, &fFits) && fFits)
				{
					UnitSndPlayEventById(ptHire->dwId, 1, 86);
				}
				else
				{
					UnitSndPlayEventById(UnitGetId(ptHire), 1, 85);
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					SMsgBreakHandlerChain(ptMsg);
					return;
				}
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
			if (ptHire->ptInventory != NULL)
			{
				ptItem = (UNIT *)INVENTORYGetLocSlot(ptHire->ptInventory, nLoc);
				if (ptItem != NULL)
				{
					ItemCreateStatList(ptItem);
					MsgSendCommandWord(97, (WORD)nLoc);
					sgdwInvPlace = 0;
					sgdwInv1013db6c = 0;
					sghSelItem = NULL;
				}
			}
		}
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall UIInvHirelingOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptHire;
	UNIT *ptItem;
	DWORD dwId;
	INVENTORY *hInventory;
	int nLoc;

	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	if (dwId == (DWORD)-1)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptHire = UnitGetFromId(dwId, 1);
	if (ptHire == NULL)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptMsg->dwHandled = 0;
	if (!UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
		return;
	if (sgdwInv6fbf8d28 && !UIInvCursorInBox(gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 95, gnUiPanelX + 304, gnScreenHeight + gnUiPanelY - 63))
		sgdwInv6fbf8d28 = 0;
	hInventory = ptHire->ptInventory;
	if (hInventory == NULL)
		return;
	sgnInvTextX = -1;
	sgnInvTextY = -1;
	sgnInvTextLowX = -1;
	sgnInvTextLowY = -1;
	sgnInvPlaceX = -1;
	sgnInvPlaceY = -1;
	sgdwInvPlace = 0;
	sgdwInv1013db6c = 0;
	sghSelItem = NULL;
	sghInv1013db7c = NULL;
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) != NULL)
		return;
	for (nLoc = 0; nLoc < 11; nLoc++)
	{
		if (sgatInvHireBodyLocs[nLoc].Left <= 0 || !UIInvCursorInBox(sgatInvHireBodyLocs[nLoc].Left, sgatInvHireBodyLocs[nLoc].Top, sgatInvHireBodyLocs[nLoc].Right, sgatInvHireBodyLocs[nLoc].Bottom))
			continue;
		ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
		if (ptItem != NULL)
		{
			sgdwInv1013db6c = 1;
			if (ptItem != sghInv1013db7c)
			{
				sgnInvTextX = (sgatInvHireBodyLocs[nLoc].Right + sgatInvHireBodyLocs[nLoc].Left) / 2;
				sgnInvTextY = sgatInvHireBodyLocs[nLoc].Top;
				sgnInvTextLowX = sgnInvTextX;
				sgnInvTextLowY = sgatInvHireBodyLocs[nLoc].Bottom;
				sghSelItem = ptItem;
				sghInv1013db7c = ptItem;
			}
		}
	}
}

static Unicode sgawszInvCubeRecipeWork[4096];

void __fastcall UIInvOpenRecipeScroll(const Unicode *pwszText, int nLanguage, DWORD dwColor)
{
	Unicode::strcpy(sgawszInvCubeRecipeWork, pwszText);
	sgdwInvRecipeColor = dwColor;
	UIChangeState(37, 0, 0);
}

void __fastcall UIInvDrawRecipeScroll(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFont;

	if (!GameIsExpansion() || !UIGetState(37))
		return;
	if (sghInv6fbf8d0c == NULL)
	{
		sghInv6fbf8d0c = UILoadCel("menu\\recipescroll");
		if (sghInv6fbf8d0c == NULL)
			return;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghInv6fbf8d0c;
	tCelContext.dwDirection = 0;
	INV_DRAW_QUARTERS(tCelContext);
	dwFont = D2WinFontSet(4);
	D2WinFontDrawText(sgawszInvCubeRecipeWork, gnUiPanelX + 80, 130 - gnUiPanelY, sgdwInvRecipeColor, 0);
	D2WinFontSet(dwFont);
}

void __stdcall UIInvRecipeScrollOnLButtonDown(_PARAMS *ptMsg)
{
	if (UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
	{
		UIChangeState(37, 1, 0);
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall UIInvRecipeScrollOnMouseMove(_PARAMS *ptMsg)
{
}
