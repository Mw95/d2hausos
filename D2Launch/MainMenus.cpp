#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Launch\\Src\\MainMenus.cpp"	/* The statement logic of MainMenusAskBox, MainMenusKeepAccount, MainMenusNewChar, MainMenusCreateChild and parts of MainMenusOpenClassSelect, MainMenusOnHero, MainMenusCreateOnRealm and MainMenusOpenTerms follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "D2Launch.h"
#include "D2gfx.h"
#include "D2Net.h"
#include "Macros.h"

static BOOL __stdcall MainMenusNameFilter(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall MainMenusOnNameChange(_PARAMS *ptMsg);
static void __fastcall MainMenusNameCheck(void);
static void __fastcall MainMenusLoginCheck(void);
static BOOL __fastcall MainMenusSaveExists(void);
static void __fastcall MainMenusNewChar(void);
static BOOL __fastcall MainMenusSetBoxText(D2WINCONTROL *ptBox, const Unicode *pwszText, DWORD dwColor, BYTE bBroken);
static void __fastcall MainMenusTcpIpShowAddress(void);
static void __fastcall MainMenusShowGateway(void);

#define NEWCHAR_GFX		"\1\1\1\1\1\0\0\0\1\1\0\0\0\0\0\0"

typedef D2WINCONTROL *D2LAUNCHCHILDREN[MAX_CHILDREN];
typedef void *D2LAUNCHHANDLES[MAX_CHILDREN];
typedef HCELFILE D2LAUNCHCELS5[5];
typedef HCELFILE D2LAUNCHCELS3[3];
typedef void *D2LAUNCHHEROES[7];
typedef char D2LAUNCHREALM[256];

static void *sgptTcpIpAddress = 0;


static void *sgptExpansionLabel = 0;
static D2LAUNCHHEROES sgaptHero = { 0 };
static void *sgptNewCharOk = 0;
static void *PLACEHOLDER_UnreferencedData_1002dac8 = 0;	/* STAND-IN: unread data of the original */

static void *sgptLoginNewPassword = 0;
static void *sgptTcpIpTimer = 0;
static void *sgptNameLabel = 0;
static void *sgptExpansionBox = 0;
static BOOL sgfPatchCancelled = 0;
static D2LAUNCHHANDLES sgaptChildren = { 0 };
static void *PLACEHOLDER_UnreferencedData_1002dbdc = 0;	/* STAND-IN: unread data of the original */
static D2COMINTREALMS * sgptRealmList = 0;
static void *sgptHardcoreBox = 0;
static void *sgptExpansionBoxGrey = 0;
static void *sgptLoginOk = 0;
PFNLAUNCHPENDING gpfnPending = { 0 };
static BOOL __stdcall MainMenusOnLadderBox(_PARAMS *ptMsg);
static BOOL __stdcall MainMenusOnAccountSettings(_PARAMS *ptMsg);
static D2LAUNCHCHILDREN sgaptSubChildren = { 0 };
static BOOL sgfConnected = 0;
static void *sgptHardcoreLabel = 0;

static void *sgptNameBox = 0;
static void *sgptTcpIpHost = 0;
static void *sgptLadderLabel = 0;
static void *sgptLoginPassword = 0;
static void *sgptGatewayButton = 0;
static void *sgptLadderBox = 0;
static void *sgptNameEdit = 0;

char gszNewPassword[24] = { 0 };
static void *sgptLoginPasswordAgain = 0;
static void *sgptLoginAccount = 0;
static void *sgptGatewayList = 0;
static void *sgptTcpIpLabel = 0;
static void *sgptTcpIpJoin = 0;

static void *sgptClassNote = 0;
INIT_PARAMS * gptParams = 0;
static void *sgptClassName = 0;
static void *sgptClassText = 0;
static void *sgptTcpIpHostHelp = 0;
static void *sgptTcpIpJoinHelp = 0;
static int sgnResult = 0;
int geMode = 0;
static BOOL sgfCharPalette = 0;
static char sgszJoinAddress[256] = { 0 };
BOOL gfConnectBoxCancelled = 0;
static HCELFILE sghCelBlizno = { 0 };
static HCELFILE sghCelTrademark = { 0 };
static HCELFILE sghCel1002ddc8 = { 0 };
static HCELFILE sghCelDiablo2 = { 0 };
static HCELFILE sghCelLogoBlackLeft = { 0 };
static HCELFILE sghCelLogoFireLeft = { 0 };
static HCELFILE sghCelLogoBlackRight = { 0 };
static HCELFILE sghCelLogoFireRight = { 0 };
static HCELFILE sghCelTitleScreen = { 0 };
static HCELFILE sghCelCursor = { 0 };
static HCELFILE sghCelCreditsBckg = { 0 };
static HCELFILE sghCel1002ddec = { 0 };
static HCELFILE sghCel1002ddf0 = { 0 };
static HCELFILE sghCelRealmSelectButton = { 0 };
static HCELFILE sghCelTallButton = { 0 };
static HCELFILE sghCelCharSelectBckgExp = { 0 };
static HCELFILE sghCelWideButton = { 0 };
static HCELFILE sghCelMediumButton = { 0 };
static HCELFILE sghCelShortButton = { 0 };
static HCELFILE sghCel1002de00 = { 0 };
static HCELFILE sghCelTextBox2 = { 0 };
static HCELFILE sghCel3WideButton = { 0 };
static HCELFILE sghCelTextBox300 = { 0 };
static HCELFILE sghCelWideButton02 = { 0 };
static HCELFILE sghCelNarrowButton = { 0 };
static HCELFILE sghCelGWListBox = { 0 };
static HCELFILE sghCel1002de08 = 0;
static HCELFILE sghCelTermsOfUseBckg = { 0 };
HCELFILE ghCelCharSelectBckg = { 0 };
static HCELFILE sghCelDifficultyLevels = { 0 };
static HCELFILE sghCelCinematicsSelection = { 0 };
static HCELFILE sghCelCinematicsSelectionExp = { 0 };
static HCELFILE sghCelCharSelectBox = { 0 };
static HCELFILE sghCelCharSelectBoxGrey = { 0 };
static HCELFILE sghCelPopUpOkCancel = { 0 };
static HCELFILE sghCelPopUpOkCancel2 = { 0 };
static HCELFILE sghCelSelectCharArrows = { 0 };
static HCELFILE sghCelCurRealm = { 0 };
static HCELFILE sghCelNarrowButton02 = { 0 };
static HCELFILE sghCelCreateNewChar = { 0 };
static HCELFILE sghCelPopUpOk = { 0 };
static HCELFILE sghCelPopUp340x224 = { 0 };
static HCELFILE sghCelPopUpWide = { 0 };
static HCELFILE sghCelPopUpLargest = { 0 };
static HCELFILE sghCelTileableDialog = { 0 };
static HCELFILE sghCelPopUpOk2 = { 0 };
static HCELFILE sghCelOkCancelButton = { 0 };
static HCELFILE sghCelCancelButton = { 0 };
static HCELFILE sghCelPassword = { 0 };
static HCELFILE sghCel1002de54 = { 0 };
static HCELFILE sghCel1002de58 = { 0 };
static HCELFILE sghCelExpansionBox = { 0 };
static HCELFILE sghCelRealmBckg = { 0 };
static HCELFILE sghCelJoinGameScrollbars = { 0 };
static HCELFILE sghCelTcpIpBckg = { 0 };
static HCELFILE sghCelIpAddressBox = { 0 };
static HCELFILE sghCelDownloadPatchBckg = { 0 };
static HCELFILE sghCelDownloadPatchBall = { 0 };
static D2LAUNCHCELS5 sgahCelAssassin = { 0 };
static D2LAUNCHCELS5 sgahCelDruid = { 0 };
static D2LAUNCHCELS5 sgahCel1002de74 = { 0 };
static D2LAUNCHCELS5 sgahCel1002de88 = { 0 };
static D2LAUNCHCELS5 sgahCel1002de9c = { 0 };
static D2LAUNCHCELS5 sgahCel1002deb0 = { 0 };
static D2LAUNCHCELS5 sgahCel1002dec4 = { 0 };
static HCELFILE sgahCel1002ded8[7] = { 0 };
static D2LAUNCHCELS3 sgahCel1002def4 = { 0 };
static HCELFILE sgahCel1002df00[2] = { 0 };
static D2LAUNCHCELS3 sgahCel1002df08 = { 0 };
static HCELFILE sgahCel1002df14[2] = { 0 };
static HCELFILE sghCel1002df1c = { 0 };
static RECT sgt1002df20 = { 0 };
static HCELFILE sghCel1002df30 = { 0 };
static HCELFILE sgahCel1002df34[2] = { 0 };
static BOOL sgfDiscCancel = 0;
static BOOL sgfDiscOk = 0;
static DWORD sgpfnCinematicsDiscOpen = 0;
static DWORD sgpfnDiscOpen = 0;
static BOOL sgfDiscCinematics = 0;
static DWORD sgadw1002df48[24] = { 0 };
static int sgnNumChildren = 0;
static int sgnNumSubChildren = 0;
static DWORD sgdw1002dfb0 = 0;
static DWORD sgdw1002dfb4 = 0;
BOOL gf1002dfb8 = 0;
static void *sgptJoinEdit = 0;
static void *sgptCreditsLeft = 0;
static void *sgptCreditsRight = 0;
static void *sgptCreditsCentre = 0;
static void *sgptCreditsTimer = 0;
static int sgnCreditsEnd = 0;
static BOOL sgfPaletteLoaded = 0;
static BOOL sgfWaitCancelled = 0;
static void *sgptPatchText = 0;
static void *sgptPatchBall = 0;
static BOOL sgfAccountHelp = 0;
static BOOL sgfNewExpansionChar = 0;
static D2LAUNCHSHARD ** sgptShardArray = 0;
static int sgnShardListSize = 0;
static DWORD sgdwLastClick = 0;
static POINT sgtLastClick = { 0 };
static BOOL sgfJoined = 0;
static BOOL sgfRealmFailed = 0;

static BOOL __stdcall MainMenusNewAccountFilter(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall MainMenusOnLoginChange(_PARAMS *ptMsg);
void __fastcall MainMenusLoadShards(void);
static void __fastcall MainMenusAccountConfirm(void);

const char * const gszPaletteCharDat = "palette\\fechar\\pal.dat";
const char * const gszPaletteCharPl2 = "palette\\fechar\\pal.pl2";
const char * const gszPaletteSkyDat = "palette\\sky\\pal.dat";
const char * const gszPaletteSkyPl2 = "palette\\sky\\pal.pl2";

static D2WINFONTDESC sgatFontDesc[9] =
{
	{ 3, 0 }, { 2, 0 }, { 7, 0 }, { 1, 0 }, { 0, 4 }, { 4, 1 }, { 5, 0 }, { 4, 0 }, { 8, 0 },
};

static D2WINANIMSTATE sgatAnimStates[45] =
{
	  { &sgahCelAssassin[0], NULL, 5, 3 },
	  { &sgahCelAssassin[1], NULL, 5, 3 },
	  { &sgahCelAssassin[2], NULL, 5, 1 },
	  { &sgahCelAssassin[3], NULL, 5, 2 },
	  { &sgahCelAssassin[4], NULL, 5, 1 },
	  { &sgahCelDruid[0], NULL, 5, 2 },
	  { &sgahCelDruid[1], NULL, 5, 2 },
	  { &sgahCelDruid[2], NULL, 5, 1 },
	  { &sgahCelDruid[3], NULL, 5, 2 },
	  { &sgahCelDruid[4], NULL, 5, 1 },
	  { &sgahCel1002de74[0], NULL, 5, 3 },
	  { &sgahCel1002de74[1], NULL, 5, 3 },
	  { &sgahCel1002de74[2], NULL, 5, 1 },
	  { &sgahCel1002de74[3], NULL, 5, 2 },
	  { &sgahCel1002de74[4], NULL, 5, 1 },
	  { &sgahCel1002de88[0], NULL, 5, 3 },
	  { &sgahCel1002de88[1], NULL, 5, 3 },
	  { &sgahCel1002de88[2], &sgahCel1002def4[0], 3, 1 },
	  { &sgahCel1002de88[3], &sgahCel1002def4[1], 3, 2 },
	  { &sgahCel1002de88[4], &sgahCel1002def4[2], 3, 1 },
	  { &sgahCel1002de9c[0], NULL, 5, 2 },
	  { &sgahCel1002de9c[1], NULL, 5, 2 },
	  { &sgahCel1002de9c[2], &sghCel1002df1c, 5, 1 },
	  { &sgahCel1002de9c[3], NULL, 5, 1 },
	  { &sgahCel1002de9c[4], NULL, 5, 1 },
	  { &sgahCel1002deb0[0], NULL, 5, 2 },
	  { &sgahCel1002deb0[1], NULL, 5, 2 },
	  { &sgahCel1002deb0[2], &sgahCel1002df08[0], 3, 1 },
	  { &sgahCel1002deb0[3], &sgahCel1002df08[1], 3, 1 },
	  { &sgahCel1002deb0[4], &sgahCel1002df08[2], 3, 1 },
	  { &sgahCel1002dec4[0], NULL, 5, 2 },
	  { &sgahCel1002dec4[1], NULL, 5, 2 },
	  { &sgahCel1002dec4[2], &sghCel1002df30, 5, 1 },
	  { &sgahCel1002dec4[3], NULL, 5, 2 },
	  { &sgahCel1002dec4[4], NULL, 5, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
};

static D2WINTEXTBOXBAR sgatBars[6] =
{
	{ 48, 501, 319 }, { 51, 456, 270 }, { 681, 467, 323 }, { 549, 491, 154 }, { 439, 391, 154 }, { 585, 457, 363 },
};

D2WIN_STRUCT sgatControls[NUM_CONTROLS] =
{
	  { D2WIN_IMAGE, 0, 479, 640, 480, 0, 0, &sghCelBlizno, MainMenusOnIntro, 0, 0, 0 },
	  { D2WIN_TIMER, 8, 0, 0, 0, 0, 0, NULL, MainMenusOnIntro, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelTrademark, MainMenusOnTitleEnd, 0, (DWORD)MainMenusOnTitleEnd, 0 },
	  { D2WIN_TIMER, 9, 0, 0, 0, 0, 0, NULL, MainMenusOnTitleEnd, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 100, 580, 600, 80, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_IMAGE, 240, 120, 320, 151, 0, 0, &sghCelDiablo2, NULL, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 400, 120, 181, 170, 0, 0, NULL, NULL, (DWORD)&sgatAnimStates[35], 0, 0 },
	  { D2WIN_ANIMIMAGE, 400, 120, 188, 177, 0, 0, NULL, NULL, (DWORD)&sgatAnimStates[40], 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelTitleScreen, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 224, 272, 35, 0, 5106, &sghCelWideButton, MainMenusOnSinglePlayer, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 266, 272, 35, 0, 5107, &sghCelWideButton02, MainMenusOnBattleNet, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 291, 272, 25, 0, 0, &sghCelNarrowButton, MainMenusOnGateway, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 333, 272, 35, 0, 5108, &sghCelWideButton, MainMenusOnOtherMultiplayer, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 528, 135, 25, 0, 5110, &sghCelShortButton, MainMenusOnCredits, 0, 0, 0 },
	  { D2WIN_BUTTON, 402, 528, 135, 25, 0, 5111, &sghCelShortButton, MainMenusOnCinematics, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 568, 272, 35, 27, 5109, &sghCelWideButton, MainMenusOnExit, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 324, 272, 35, 0, 5106, &sghCelWideButton, MainMenusOnSinglePlayer, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 366, 272, 35, 0, 5107, &sghCelWideButton02, MainMenusOnBattleNet, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 391, 272, 25, 0, 0, &sghCelNarrowButton, MainMenusOnGateway, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 433, 272, 35, 0, 5108, &sghCelWideButton, MainMenusOnOtherMultiplayer, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 150, 300, 500, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 34 },
	  { D2WIN_IMAGE, 319, 347, 169, 26, 0, 0, &sghCelTextBox2, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 401, 169, 26, 0, 0, &sghCelTextBox2, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 455, 169, 26, 0, 0, &sghCelTextBox2, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 455, 169, 26, 0, 0, &sghCelTextBox2, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 509, 169, 26, 0, 0, &sghCelTextBox2, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 321, 340, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 394, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 448, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 448, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 502, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 0, 260, 800, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 200, 350, 400, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 0, 310, 800, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_EDITBOX, 322, 342, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnLogin, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 322, 396, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnLogin, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_BUTTON, 264, 572, 272, 35, 0, 5221, &sghCelWideButton, MainMenusOnNewAccount, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 528, 272, 35, 0, 11108, &sghCelWideButton, MainMenusOnAccountSettings, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 484, 272, 35, 13, 5288, &sghCel3WideButton, MainMenusOnLogin, 0, 0, 32 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, MainMenusOnLoginExit, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 590, 545, 205, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelCreditsBckg, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 578, 128, 35, 27, 5101, &sghCelMediumButton, MainMenusOnTitleEnd, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 560, 615, 250, 610, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[5], 144 },
	  { D2WIN_TEXTBOX, 570, 615, 250, 610, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[5], 128 },
	  { D2WIN_TEXTBOX, 440, 615, 250, 610, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[5], 130 },
	  { D2WIN_TIMER, 50, 0, 0, 0, 0, 0, NULL, MainMenusOnCreditsTimer, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 400, 615, 250, 610, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[5], 144 },
	  { D2WIN_TEXTBOX, 410, 615, 250, 610, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[5], 128 },
	  { D2WIN_TEXTBOX, 280, 615, 250, 610, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[5], 130 },
	  { D2WIN_IMAGE, 237, 555, 326, 341, 0, 0, &sghCelCinematicsSelection, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 262, 283, 272, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 262, 316, 272, 35, 0, 4137, &sghCelWideButton, MainMenusOnFilmIntro, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 359, 272, 35, 0, 4138, &sghCelWideButton, MainMenusOnFilmActTwoStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 402, 272, 35, 0, 4139, &sghCelWideButton, MainMenusOnFilmActThreeStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 445, 272, 35, 0, 4140, &sghCelWideButton, MainMenusOnFilmActFourStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 488, 272, 35, 0, 5113, &sghCelWideButton, MainMenusOnFilmEnd, 0, 0, 0 },
	  { D2WIN_BUTTON, 334, 538, 128, 35, 27, 5103, &sghCelMediumButton, MainMenusOnCinematicsCancel, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5103, &sghCelCancelButton, MainMenusOnDiscCancel, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 13, 5102, &sghCelCancelButton, MainMenusOnCinematicsDiscOk, 0, 0, 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelCancelButton, MainMenusOnPlayDiscOk, 0, 0, 2 },
	  { D2WIN_IMAGE, 237, 505, 326, 427, 0, 0, &sghCelCinematicsSelectionExp, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 262, 153, 272, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 262, 181, 272, 35, 0, 21797, &sghCelWideButton, MainMenusOnFilmIntro, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 224, 272, 35, 0, 21798, &sghCelWideButton, MainMenusOnFilmActTwoStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 268, 272, 35, 0, 21799, &sghCelWideButton, MainMenusOnFilmActThreeStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 310, 272, 35, 0, 21800, &sghCelWideButton, MainMenusOnFilmActFourStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 353, 272, 35, 0, 21801, &sghCelWideButton, MainMenusOnFilmEnd, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 396, 272, 35, 0, 21802, &sghCelWideButton, MainMenusOnFilmExpansionIntro, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 439, 272, 35, 0, 21803, &sghCelWideButton, MainMenusOnFilmExpansionEnd, 0, 0, 0 },
	  { D2WIN_BUTTON, 334, 488, 128, 35, 27, 5103, &sghCelMediumButton, MainMenusOnCinematicsCancel, 0, 0, 0 },
	  { D2WIN_IMAGE, 237, 555, 340, 340, 0, 0, &sghCelGWListBox, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 237, 270, 340, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 257, 345, 320, 84, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_TEXTBOX, 257, 500, 292, 160, 0, 0, &sghCelJoinGameScrollbars, MainMenusOnGatewayList, (DWORD)&sgatBars[3], (DWORD)&sgatFontDesc[6], 13 },
	  { D2WIN_BUTTON, 281, 538, 96, 32, 13, 5102, &sghCelCancelButton, MainMenusOnGatewayOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 436, 538, 96, 32, 27, 5103, &sghCelCancelButton, MainMenusOnGatewayCancel, 0, 0, 0 },
	  { D2WIN_IMAGE, 103, 526, 593, 451, 0, 0, &sghCelTermsOfUseBckg, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 120, 467, 560, 318, 0, 0, &sghCelJoinGameScrollbars, NULL, (DWORD)&sgatBars[2], (DWORD)&sgatFontDesc[7], 4 },
	  { D2WIN_BUTTON, 525, 513, 128, 35, 0, 5181, &sghCelMediumButton, MainMenusOnTermsAgree, 0, 0, 0 },
	  { D2WIN_BUTTON, 133, 513, 128, 35, 13, 5182, &sghCelMediumButton, MainMenusOnToLoginScreen, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 103, 173, 570, 69, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_BUTTON, 900, 900, 128, 35, 38, 0, NULL, MainMenusOnTermsUp, 0, 0, 6 },
	  { D2WIN_BUTTON, 900, 900, 128, 35, 40, 0, NULL, MainMenusOnTermsDown, 0, 0, 6 },
	  { D2WIN_EDITBOX, 322, 342, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnNewAccountOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 322, 396, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnNewAccountOk, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_EDITBOX, 322, 450, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnNewAccountOk, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCelMediumButton, MainMenusOnNewAccountOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, MainMenusOnToLoginScreen, 0, 0, 0 },
	  { D2WIN_EDITBOX, 322, 342, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 322, 396, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_EDITBOX, 322, 450, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_EDITBOX, 322, 504, 162, 19, 8, 4, NULL, NULL, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCelMediumButton, MainMenusOnChangePassword, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, BNetOnAccountSettings, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 103, 173, 570, 69, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_TEXTBOX, 110, 480, 570, 318, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_TEXTBOX, 110, 610, 570, 318, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_TEXTBOX, 110, 700, 570, 318, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_BUTTON, 525, 513, 128, 35, 13, 5102, &sghCelMediumButton, MainMenusOnAccountCreate, 0, 0, 0 },
	  { D2WIN_BUTTON, 133, 513, 128, 35, 27, 5103, &sghCelMediumButton, MainMenusOnAccountCancel, 0, 0, 0 },
	  { D2WIN_IMAGE, 513, 80, 272, 73, 0, 0, &sghCelCurRealm, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 559, 33, 183, 18, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 513, 105, 272, 25, 0, 11057, &sghCelNarrowButton02, CharSelOnGateway, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 528, 96, 246, 47, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_IMAGE, 609, 83, 182, 71, 0, 0, &sghCelCurRealm, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 629, 44, 145, 21, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 609, 113, 182, 30, 0, 11057, &sghCelNarrowButton02, CharSelOnGateway, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 626, 100, 151, 44, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_IMAGE, 451, 455, 340, 340, 0, 0, &sghCelGWListBox, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 451, 173, 340, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 461, 230, 320, 70, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_TEXTBOX, 471, 400, 292, 160, 0, 0, &sghCelJoinGameScrollbars, CharSelOnGatewayList, (DWORD)&sgatBars[4], (DWORD)&sgatFontDesc[6], 13 },
	  { D2WIN_BUTTON, 495, 438, 96, 32, 13, 5102, &sghCelCancelButton, CharSelOnGatewayOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 650, 438, 96, 32, 27, 5103, &sghCelCancelButton, CharSelOnGatewayCancel, 0, 0, 0 },
	  { D2WIN_IMAGE, 127, 455, 340, 340, 0, 0, &sghCelGWListBox, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 127, 173, 340, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 137, 230, 320, 70, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_TEXTBOX, 147, 400, 292, 160, 0, 0, &sghCelJoinGameScrollbars, CharSelOnGatewayList, (DWORD)&sgatBars[4], (DWORD)&sgatFontDesc[6], 13 },
	  { D2WIN_BUTTON, 171, 438, 96, 32, 13, 5102, &sghCelCancelButton, CharSelOnGatewayOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 326, 438, 96, 32, 27, 5103, &sghCelCancelButton, CharSelOnGatewayCancel, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 33, 530, 448, 120, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[7], 0 },
	  { D2WIN_TIMER, 50, 0, 0, 0, 0, 0, NULL, CharSelOnTimer, 0, 0, 0 },
	  { D2WIN_BUTTON, 514, 572, 272, 35, 0, 5273, &sghCelWideButton, MainMenusOnNewCharacter, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, MainMenusOnCharSelExit, 0, 0, 0 },
	  { D2WIN_BUTTON, 193, 572, 128, 35, 0, 5272, &sghCelMediumButton, CharSelOnDelete, 0, 0, 0 },
	  { D2WIN_BUTTON, 353, 572, 128, 35, 13, 5102, &sghCelMediumButton, CharSelOnOk, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 514, 153, 200, 92, 76, 5, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 246, 200, 92, 76, 5, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 339, 200, 92, 76, 5, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 432, 200, 92, 76, 5, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 525, 200, 92, 76, 5, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 37, 178, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 309, 178, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 37, 271, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 309, 271, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 37, 364, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 309, 364, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 37, 457, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 309, 457, 200, 92, 76, 3, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 237, 178, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 509, 178, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 237, 271, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 509, 271, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 237, 364, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 509, 364, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 237, 457, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 509, 457, 72, 93, 0, 0, NULL, CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 37, 178, 547, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 37, 178, 547, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[7], 2 },
	  { D2WIN_IMAGE, 514, 1000, 272, 93, 0, 0, &sghCelCharSelectBox, NULL, 0, (DWORD)CharSelOnKey, 0 },
	  { D2WIN_IMAGE, 514, 1000, 272, 93, 0, 0, &sghCelCharSelectBoxGrey, NULL, 0, (DWORD)CharSelOnKey, 0 },
	  { D2WIN_TEXTBOX, 514, 385, 272, 93, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 634, 50, 29, 20, 105, 0, &sghCelSelectCharArrows, CharSelOnUp, 0, 0, 8 },
	  { D2WIN_BUTTON, 634, 555, 29, 20, 99, 0, &sghCelSelectCharArrows, CharSelOnDown, 2, 0, 16 },
	  { D2WIN_TEXTBOX, 70, 103, 450, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 34 },
	  { D2WIN_TEXTBOX, 85, 78, 466, 42, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 34 },
	  { D2WIN_TEXTBOX, 86, 143, 400, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 86, 178, 400, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_IMAGE, 512, 150, 84, 86, 0, 0, &sghCelCreateNewChar, NULL, 0, (DWORD)CharSelOnKey, 0 },
	  { D2WIN_TEXTBOX, 86, 300, 400, 200, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[8], 2 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelCharSelectBckgExp, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCelMediumButton, CharSelOnOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, MainMenusOnCharSelExit, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 528, 168, 60, 0, 10832, &sghCelTallButton, MainMenusOnNewCharacter, 0, 0, 64 },
	  { D2WIN_BUTTON, 233, 528, 168, 60, 0, 22732, &sghCelTallButton, CharSelOnConvert, 0, 0, 64 },
	  { D2WIN_BUTTON, 433, 528, 168, 60, 0, 5272, &sghCelTallButton, CharSelOnDelete, 0, 0, 64 },
	  { D2WIN_TEXTBOX, 564, 457, 34, 371, 0, 0, &sghCelJoinGameScrollbars, CharSelOnScroll, (DWORD)&sgatBars[5], (DWORD)&sgatFontDesc[6], 5 },
	  { D2WIN_BUTTON, 264, 297, 272, 35, 0, 10018, &sghCelWideButton, CharSelOnDifficultyNormal, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 340, 272, 35, 0, 10017, &sghCelWideButton, CharSelOnDifficultyNightmare, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 383, 272, 35, 0, 10016, &sghCelWideButton, CharSelOnDifficultyHell, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 264, 260, 272, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_IMAGE, 237, 400, 326, 200, 0, 0, &sghCelDifficultyLevels, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 900, 900, 10, 10, 27, 0, NULL, MainMenusOnDifficultyCancel, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 0, 80, 800, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCel1002de00, MainMenusOnToCharSel, 0, 0, 0 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCel1002de00, MainMenusOnNewCharOk, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCel1002ddec, NULL, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 345, 470, 110, 127, 1, 3, &sghCel1002ddf0, NULL, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 345, 454, 110, 127, 1, 3, &sghCel1002ddf0, NULL, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 195, 341, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[10], (DWORD)MainMenusOnHoverAmazon, 0 },
	  { D2WIN_ANIMIMAGE, 301, 333, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[15], (DWORD)MainMenusOnHoverNecromancer, 0 },
	  { D2WIN_ANIMIMAGE, 400, 330, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[20], (DWORD)MainMenusOnHoverBarbarian, 0 },
	  { D2WIN_ANIMIMAGE, 521, 344, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[25], (DWORD)MainMenusOnHoverSorceress, 0 },
	  { D2WIN_ANIMIMAGE, 610, 359, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[30], (DWORD)MainMenusOnHoverPaladin, 0 },
	  { D2WIN_ANIMIMAGE, 217, 360, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[15], (DWORD)MainMenusOnHoverNecromancer, 0 },
	  { D2WIN_ANIMIMAGE, 626, 353, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[25], (DWORD)MainMenusOnHoverSorceress, 0 },
	  { D2WIN_ANIMIMAGE, 521, 339, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[30], (DWORD)MainMenusOnHoverPaladin, 0 },
	  { D2WIN_ANIMIMAGE, 100, 337, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[10], (DWORD)MainMenusOnHoverAmazon, 0 },
	  { D2WIN_TEXTBOX, 339, 581, 100, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 560, 15, 16, 0, 0, &sghCel1002de58, MainMenusOnHardcoreBox, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 339, 561, 200, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 540, 15, 16, 0, 0, &sghCel1002de58, MainMenusOnLadderBox, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 339, 581, 200, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 560, 15, 16, 0, 0, &sghCel1002de58, MainMenusOnLadderBox, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 339, 601, 200, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 580, 15, 16, 0, 0, &sghCel1002de58, MainMenusOnLadderBox, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 0, 180, 800, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 250, 210, 300, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 210, 610, 430, 120, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_IMAGE, 319, 519, 169, 26, 0, 0, &sghCel1002de54, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 321, 512, 200, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 339, 561, 100, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 540, 15, 16, 0, 0, &sghCel1002de58, MainMenusOnHardcoreBox, 0, 0, 2 },
	  { D2WIN_EDITBOX, 318, 510, 157, 16, 8, 4, NULL, NULL, (DWORD)MainMenusOnNewCharOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 0, 5103, &sghCelOkCancelButton, MainMenusOnHardcoreCancel, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 0, 5102, &sghCelOkCancelButton, MainMenusOnHardcoreOk, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 320, 264, 120, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_ANIMIMAGE, 232, 364, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[0], (DWORD)MainMenusOnHoverAssassin, 0 },
	  { D2WIN_ANIMIMAGE, 720, 370, 88, 184, 0, 0, NULL, MainMenusOnHero, (DWORD)&sgatAnimStates[5], (DWORD)MainMenusOnHoverDruid, 0 },
	  { D2WIN_TEXTBOX, 339, 561, 200, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 540, 15, 16, 0, 0, &sghCel1002de58, MainMenusOnExpansionBox, 0, 0, 2 },
	  { D2WIN_IMAGE, 319, 540, 15, 16, 0, 0, &sghCelExpansionBox, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel2, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5167, &sghCelCancelButton, CharSelOnDeleteNo, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 0, 5166, &sghCelCancelButton, CharSelOnDeleteYes, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 320, 264, 120, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel2, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5167, &sghCelCancelButton, CharSelOnConvertNo, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 0, 5166, &sghCelCancelButton, CharSelOnConvertYes, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 310, 264, 120, 9, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 2 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOk, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 27, 5103, &sghCelCancelButton, MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 300, 264, 100, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelCancelButton, MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_IMAGE, 222, 426, 340, 224, 0, 0, &sghCelPopUp340x224, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 330, 416, 128, 35, 27, 5103, &sghCelMediumButton, MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 222, 280, 340, 60, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 222, 360, 340, 70, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 222, 370, 340, 20, 10, 4, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_IMAGE, 195, 422, 410, 245, 0, 0, &sghCelPopUpWide, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 412, 128, 35, 13, 5102, &sghCelMediumButton, MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 195, 237, 410, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 199, 377, 402, 140, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_IMAGE, 158, 460, 485, 290, 0, 0, &sghCelPopUpLargest, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 450, 128, 35, 13, 5102, &sghCelMediumButton, MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 158, 220, 485, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 162, 420, 477, 200, 10, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 162, 320, 477, 100, 10, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 162, 420, 477, 100, 10, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_IMAGE, 158, 460, 485, 290, 0, 0, &sghCelPopUpLargest, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 450, 128, 35, 13, 5102, &sghCelMediumButton, MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 158, 220, 485, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 162, 270, 477, 50, 10, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 158, 310, 485, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 162, 420, 477, 100, 10, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOk2, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelOkCancelButton, MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 320, 264, 120, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 27, 5103, &sghCelOkCancelButton, MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_TIMER, 40, 0, 0, 0, 0, 0, NULL, MainMenusOnConnectTimer, 0, 0, 0 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 27, 5103, &sghCelCancelButton, MainMenusOnPatchCancel, 0, 0, 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelCancelButton, MainMenusOnPatchCancel, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 337, 264, 120, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 264, 310, 272, 35, 0, 5115, &sghCelWideButton, MainMenusOnOpenBattleNet, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 350, 272, 35, 0, 5116, &sghCelWideButton, MainMenusOnTcpIp, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 568, 272, 35, 27, 5103, &sghCelWideButton, MainMenusOnTitleEnd, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelTcpIpBckg, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 100, 76, 600, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_TEXTBOX, 270, 156, 272, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 265, 171, 272, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 265, 206, 272, 35, 0, 5118, &sghCelWideButton, MainMenusOnHostGame, 0, (DWORD)MainMenusOnHostHover, 0 },
	  { D2WIN_BUTTON, 265, 264, 272, 35, 0, 5119, &sghCelWideButton, MainMenusOnJoinGame, 0, (DWORD)MainMenusOnJoinHover, 0 },
	  { D2WIN_TEXTBOX, 265, 520, 272, 210, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[8], 2 },
	  { D2WIN_TEXTBOX, 265, 520, 272, 210, 2, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[8], 2 },
	  { D2WIN_BUTTON, 39, 571, 128, 35, 27, 5103, &sghCelMediumButton, MainMenusOnOtherMultiplayer, 0, 0, 0 },
	  { D2WIN_TIMER, 5000, 0, 0, 0, 0, 0, NULL, MainMenusOnTcpIpTimer, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 300, 250, 200, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_EDITBOX, 300, 268, 213, 20, 0, 0, NULL, NULL, (DWORD)MainMenusOnJoinOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 291, 270, 218, 26, 0, 0, &sghCelIpAddressBox, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel2, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5103, &sghCelCancelButton, MainMenusOnJoinCancel, 0, 0, 0 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 13, 5102, &sghCelCancelButton, MainMenusOnJoinOk, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 0, 96, 800, 30, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 323, 134, 300, 30, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 16 },
	  { D2WIN_TEXTBOX, 351, 134, 425, 30, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 0 },
	  { D2WIN_TEXTBOX, 0, 599, 200, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelDownloadPatchBckg, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 400, 300, 207, 172, 0, 0, &sghCelDownloadPatchBall, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 336, 540, 128, 35, 27, 5103, &sghCelMediumButton, MainMenusOnPatchCancel, 0, 0, 0 },
	  { D2WIN_FRAMEIMAGE, 195, 422, 410, 245, 4, 4, &sghCelTileableDialog, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 412, 128, 35, 0, 0, &sghCelMediumButton, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 415, 412, 128, 35, 0, 0, &sghCelMediumButton, NULL, 0, 0, 0 },
	  { D2WIN_BUTTON, 255, 412, 128, 35, 0, 0, &sghCelMediumButton, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 195, 237, 410, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 199, 377, 402, 140, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 199, 377, 402, 180, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_IMAGE, 250, 347, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_IMAGE, 250, 401, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 200, 350, 400, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 200, 515, 400, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 252, 340, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 252, 394, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 253, 342, 293, 19, 8, 4, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 253, 396, 293, 19, 8, 4, NULL, NULL, 0, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_BUTTON, 265, 527, 272, 35, 13, 11097, &sghCelWideButton, BNetOnMailOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 265, 572, 272, 35, 0, 11098, &sghCelWideButton, BNetOnMailSkip, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5103, &sghCelMediumButton, BNetOnMailCancel, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 0, 310, 800, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 0, 11062, &sghCelMediumButton, BNetOnResetPasswordOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5103, &sghCelMediumButton, BNetOnAccountSettings, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 158, 500, 480, 220, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 248, 427, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 250, 420, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 251, 422, 293, 19, 8, 4, NULL, NULL, (DWORD)BNetOnResetPasswordOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 248, 477, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 250, 470, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 251, 472, 293, 19, 8, 4, NULL, NULL, (DWORD)BNetOnResetPasswordOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_TEXTBOX, 0, 285, 800, 35, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 0, 300, 800, 16, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 0, 385, 800, 16, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 0, 470, 800, 16, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 264, 335, 272, 35, 0, 11050, &sghCel3WideButton, BNetOnChangePassword, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 420, 272, 35, 0, 11113, &sghCel3WideButton, BNetOnResetPassword, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 505, 272, 35, 0, 11115, &sghCel3WideButton, BNetOnChangeMail, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5103, &sghCelMediumButton, BNetOnLogin, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 0, 310, 800, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 158, 500, 480, 220, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 248, 402, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 250, 395, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 251, 397, 293, 19, 8, 4, NULL, NULL, (DWORD)BNetOnChangeMailOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 248, 452, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 250, 445, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 251, 447, 293, 19, 8, 4, NULL, NULL, (DWORD)BNetOnChangeMailOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 248, 502, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 250, 495, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 251, 497, 293, 19, 8, 4, NULL, NULL, (DWORD)BNetOnChangeMailOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 248, 552, 300, 26, 0, 0, &sghCelTextBox300, NULL, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 250, 545, 300, 32, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_EDITBOX, 251, 547, 293, 19, 8, 4, NULL, NULL, (DWORD)BNetOnChangeMailOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 0, 11062, &sghCelMediumButton, BNetOnChangeMailOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5103, &sghCelMediumButton, BNetOnAccountSettings, 0, 0, 0 },
};

static int sgnClassHover = -1;
static int sgnClass = -1;
static int PLACEHOLDER_UnreferencedData_1002a4dc = -1;	/* STAND-IN: unread data of the original */

static void __fastcall MainMenusFreeCels(void);
static void __fastcall MainMenusLogo(void);
static void __fastcall MainMenusTitle(void);

void __fastcall MainMenusSetPending(PFNLAUNCHPENDING pfnPending)
{
	gpfnPending = pfnPending;
}

void __fastcall MainMenusSetWaitMark(BOOL fUnused)
{
	gf1002dfb8 = TRUE;
}

BOOL __fastcall MainMenusGetWaitMark(void)
{
	return gf1002dfb8;
}

BOOL __stdcall MainMenusMcpLoopCreateCharacter(DWORD dwPass)
{
	D2MCPPoll();
	if (D2MCPGetCreateCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetCreateCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __stdcall MainMenusMcpLoopSelectCharacter(DWORD dwPass)
{
	D2MCPPoll();
	if (D2MCPGetSelectCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetSelectCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __stdcall MainMenusMcpLoopDeleteCharacter(DWORD dwPass)
{
	D2MCPPoll();
	if (D2MCPGetDeleteCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetDeleteCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __stdcall MainMenusMcpLoopUpgradeCharacter(DWORD dwPass)
{
	D2MCPPoll();
	if (D2MCPGetUpgradeCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetUpgradeCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}


static __inline void __fastcall MainMenusStartMusic(void)
{
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
}

BOOL __fastcall MainMenusLoadPalette(const char *pszDat, const char *pszPl2)
{
	char szPl2[260];
	char szDat[260];

	sgfPaletteLoaded = TRUE;
	wsprintfA(szDat, "%s\\%s", "DATA\\GLOBAL", pszDat);
	wsprintfA(szPl2, "%s\\%s", "DATA\\GLOBAL", pszPl2);
	sgfCharPalette = strcmp(pszDat, gszPaletteCharDat) == 0;
	D2WinPaletteLoad(szDat, szPl2);
	return TRUE;
}

D2WINCONTROL * __fastcall MainMenusCreateBoxChild(int nControl)
{
	D2WINCONTROL *ptChild;

#line 1549
	D2ASSERT(sgnNumSubChildren < MAX_CHILDREN);
	ptChild = (D2WINCONTROL *)D2WinCreateChild(&sgatControls[nControl]);
	sgaptSubChildren[sgnNumSubChildren] = ptChild;
	sgnNumSubChildren++;
	return ptChild;
}

void __fastcall MainMenusDestroyBoxChildren(void)
{
	int i;

	for (i = 0; i < sgnNumSubChildren; i++)
		D2WinDestroyChild((void **)&sgaptSubChildren[i]);
	sgnNumSubChildren = 0;
}

void *__fastcall MainMenusCreateChild(int nControl)
{
	D2WINCONTROL *ptChild;

#line 1572
	D2ASSERT(sgnNumChildren < MAX_CHILDREN);
	ptChild = (D2WINCONTROL *)D2WinCreateChild(&sgatControls[nControl]);
	sgaptChildren[sgnNumChildren] = ptChild;
	sgnNumChildren++;
	return ptChild;
}

void __stdcall MainMenusRestorePalette(void)
{
	MainMenusLoadPalette(gszPaletteCharDat, gszPaletteCharPl2);
	sgfPaletteLoaded = FALSE;
}

void __fastcall MainMenusClear(void)
{
	int i;

	for (i = 0; i < sgnNumChildren; i++)
		D2WinDestroyChild(&sgaptChildren[i]);
	sgdw1002dfb0 = 0;
	sgdw1002dfb4 = 0;
	sgnNumChildren = 0;
	MainMenusDestroyBoxChildren();
	D2WinSetBackground(0);
	if (sgfPaletteLoaded)
		MainMenusRestorePalette();
	CharSelFree();
	CharSelCacheFree();
	D2WinShowCursor(TRUE);
}

BOOL __stdcall MainMenusOnToLogin(_PARAMS *ptMsg)
{
	gf1002dfb8 = TRUE;
	MainMenusOpenLogin();
	return TRUE;
}

void __fastcall MainMenusTitleBox(const Unicode *pwszTitle, const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(231);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(232);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(233);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszTitle, 0, 0);
	ptChild = MainMenusCreateBoxChild(234);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

void __fastcall MainMenusTitleBoxLarge(const Unicode *pwszTitle, const Unicode *pwszText, const Unicode *pwszText2, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(235);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(236);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(237);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszTitle, 0, 0);
	if (!pwszText2 || !*pwszText2)
	{
		ptChild = MainMenusCreateBoxChild(238);
		D2WinChildSetOnTop(ptChild, TRUE);
		MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	}
	else
	{
		ptChild = MainMenusCreateBoxChild(239);
		D2WinChildSetOnTop(ptChild, TRUE);
		MainMenusSetBoxText(ptChild, pwszText, 0, 0);
		ptChild = MainMenusCreateBoxChild(240);
		D2WinChildSetOnTop(ptChild, TRUE);
		MainMenusSetBoxText(ptChild, pwszText2, 4, 0);
	}
	MainMenusSetPending(pfnAfter);
}

static BOOL __fastcall MainMenusSetBoxText(D2WINCONTROL *ptBox, const Unicode *pwszText, DWORD dwColor, BYTE bBroken)
{
	Unicode awszText[1024];
	Unicode *pwszLine;
	Unicode *pwsz;

	Unicode::strncpy(awszText, pwszText, 1024);
	pwszLine = pwsz = awszText;
	if (pwsz->wUnit)
	{
		do
		{
			if (pwsz->wUnit == '\n')
			{
				*pwsz = 0;
				D2WinTextBoxAddColorLineUnicode(ptBox, pwszLine, dwColor, bBroken, 0);
				pwszLine = pwsz + 1;
			}
			pwsz++;
		} while (pwsz->wUnit);
		if (pwszLine < pwsz)
			D2WinTextBoxAddColorLineUnicode(ptBox, pwszLine, dwColor, bBroken, 0);
	}
	return TRUE;
}

void __fastcall MainMenusParmBox(const Unicode *pwszTitle, const Unicode *pwszText, const Unicode *pwszParm, const Unicode *pwszText2, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(241);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(242);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(243);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszTitle, 0, 0);
	ptChild = MainMenusCreateBoxChild(244);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	ptChild = MainMenusCreateBoxChild(245);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszParm, 0, 0);
	ptChild = MainMenusCreateBoxChild(246);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText2, 4, 0);
	MainMenusSetPending(pfnAfter);
}

void __fastcall MainMenusCancelBox(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter, BOOL fOk)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;
	int nButton;

	MainMenusDestroyBoxChildren();
	if (sgfCharPalette)
	{
		ptBox = MainMenusCreateBoxChild(247);
		D2WinSetInputChild(ptBox, TRUE);
		nButton = fOk != FALSE ? 248 : 250;
		ptButton = MainMenusCreateBoxChild(nButton);
		ptText = MainMenusCreateBoxChild(249);
	}
	else
	{
		ptBox = MainMenusCreateBoxChild(222);
		D2WinSetInputChild(ptBox, TRUE);
		nButton = fOk != FALSE ? 225 : 223;
		ptButton = MainMenusCreateBoxChild(nButton);
		ptText = MainMenusCreateBoxChild(224);
	}
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusSetBoxText(ptText, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

/* FIT: nButton as in MainMenusCancelBox: inline size. 1.14d has one box function with fOk (0x433380) and two wrappers, FALSE (0x433440) and TRUE (0x433450).
   With that text MainMenusFailBox and MainMenusNoticeBox are needless and every function in the image is equal (MainMenusOnCreateLocal, which opens, is not in it: the linker drops
   it), but the dropped copies have 78 relocations more, so .reloc and the choice among folded functions differ. It hangs on the dropped functions */
void __fastcall MainMenusOkBox(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;
	int nButton;

	MainMenusDestroyBoxChildren();
	if (sgfCharPalette)
	{
		ptBox = MainMenusCreateBoxChild(247);
		D2WinSetInputChild(ptBox, TRUE);
		nButton = 248;
		ptButton = MainMenusCreateBoxChild(nButton);
		ptText = MainMenusCreateBoxChild(249);
	}
	else
	{
		ptBox = MainMenusCreateBoxChild(222);
		D2WinSetInputChild(ptBox, TRUE);
		nButton = 225;
		ptButton = MainMenusCreateBoxChild(nButton);
		ptText = MainMenusCreateBoxChild(224);
	}
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusSetBoxText(ptText, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}


void __fastcall MainMenusAskBox(const Unicode *pwszTitle, const Unicode *pwszText, int okButtonString, int nCancelText, PFNLAUNCHBUTTON pfnOk, PFNLAUNCHBUTTON pfnCancel, BOOL fEnter, BOOL fEscape)
{
	D2WINCONTROL *ptChild;
	int nButtons;

#line 1859
	D2ASSERT(okButtonString);
	nButtons = 1;
	if (nCancelText)
		nButtons = 2;
	MainMenusDestroyBoxChildren();
	switch (nButtons)
	{
	case 1:
		ptChild = MainMenusCreateBoxChild(231);
		D2WinSetInputChild(ptChild, TRUE);
		D2WinChildSetOnTop(ptChild, TRUE);
		sgatControls[282].field_18 = okButtonString;
		if (fEscape)
			sgatControls[282].field_14 = VK_ESCAPE;
		else
			sgatControls[282].field_14 = fEnter ? VK_RETURN : 0;
		sgatControls[282].pfnCallback = pfnOk;
		ptChild = MainMenusCreateBoxChild(282);
		D2WinChildSetOnTop(ptChild, TRUE);
		break;
	case 2:
		ptChild = MainMenusCreateBoxChild(281);
		D2WinSetInputChild(ptChild, TRUE);
		D2WinChildSetOnTop(ptChild, TRUE);
		sgatControls[283].field_18 = okButtonString;
		sgatControls[283].field_14 = fEnter ? VK_RETURN : 0;
		sgatControls[283].pfnCallback = pfnOk;
		ptChild = MainMenusCreateBoxChild(283);
		D2WinChildSetOnTop(ptChild, TRUE);
		sgatControls[284].field_18 = nCancelText;
		sgatControls[284].field_14 = fEnter ? VK_ESCAPE : 0;
		sgatControls[284].pfnCallback = pfnCancel;
		ptChild = MainMenusCreateBoxChild(284);
		D2WinChildSetOnTop(ptChild, TRUE);
		break;
	}
	if (pwszTitle)
	{
		ptChild = MainMenusCreateBoxChild(285);
		D2WinChildSetOnTop(ptChild, TRUE);
		D2WinTextBoxAddLineUnicode(ptChild, pwszTitle);
	}
	ptChild = MainMenusCreateBoxChild(pwszTitle ? 286 : 287);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddLineUnicode(ptChild, pwszText);
}

BOOL __stdcall MainMenusOnAskClose(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	return TRUE;
}

void __fastcall MainMenusCancelWait(void)
{
	sgfWaitCancelled = TRUE;
}

BOOL __fastcall MainMenusWaitCancelled(void)
{
	return sgfWaitCancelled;
}


static void __fastcall MainMenusFailBox(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	MainMenusCancelBox(pwszText, pfnAfter, TRUE);
}


static void __fastcall MainMenusNoticeBox(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	MainMenusOkBox(pwszText, pfnAfter);
}

void __fastcall MainMenusMessageBox(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(247);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(250);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(249);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

void __fastcall MainMenusWaitBox(void)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;

	MainMenusDestroyBoxChildren();
	gf1002dfb8 = TRUE;
	sgfWaitCancelled = FALSE;
	if (sgfCharPalette)
	{
		ptBox = MainMenusCreateBoxChild(247);
		D2WinSetInputChild(ptBox, FALSE);
		ptButton = MainMenusCreateBoxChild(250);
		ptText = MainMenusCreateBoxChild(249);
	}
	else
	{
		ptBox = MainMenusCreateBoxChild(222);
		D2WinSetInputChild(ptBox, FALSE);
		ptButton = MainMenusCreateBoxChild(223);
		ptText = MainMenusCreateBoxChild(224);
	}
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	D2WinTextBoxAddLineUnicode(ptText, StrGetStringByIndex(5243));
	gpfnPending = MainMenusCancelWait;
}


BOOL __stdcall MainMenusOnConnectTimer(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	gpfnPending = MainMenusCancelWait;
	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(222);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(253);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(254);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddLineUTF(ptChild, "Can't connect to Battle.Net. Try again later.");
	return TRUE;
}

BOOL __stdcall MainMenusOnLoginAgain(_PARAMS *ptMsg)
{
	gpfnPending = MainMenusCancelWait;
	MainMenusDestroyBoxChildren();
	MainMenusOpenLogin();
	return TRUE;
}

DWORD __fastcall MainMenusConnectBox(void)
{
	D2WINCONTROL *ptChild;
	D2WINCONTROL *ptText;

	MainMenusDestroyBoxChildren();
	gf1002dfb8 = TRUE;
	sgfWaitCancelled = FALSE;
	ptChild = MainMenusCreateBoxChild(222);
	D2WinSetInputChild(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(252);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptText = MainMenusCreateBoxChild(224);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusCreateBoxChild(251);
	return D2WinTextBoxAddLineUnicode(ptText, StrGetStringByIndex(5243));
}

void __fastcall MainMenusCloseBox(void)
{
	int i;

	for (i = 0; i < sgnNumSubChildren; i++)
		D2WinDestroyChild((void **)&sgaptSubChildren[i]);
	sgnNumSubChildren = 0;
}

void __fastcall MainMenusPatchScreen(void)
{
	char szPercent[100];
	void *ptChild;
	int nPercent;

	MainMenusBackground();
	MainMenusCreateChild(278);
	sgptPatchBall = MainMenusCreateChild(279);
	D2WinImageSetDrawMode(sgptPatchBall, 3);
	sgptPatchText = MainMenusCreateChild(275);
	nPercent = gptComInt->pfnGetProgress();
	if (nPercent > 100)
		nPercent = 100;
	ptChild = MainMenusCreateChild(276);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5178), 0, 0, 0);
	ptChild = MainMenusCreateChild(274);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5179), 0, 0, 0);
	MainMenusCreateChild(280);
	D2WinImageSetCel(sgptPatchBall, D2WinImageGetCels(sgptPatchBall) * nPercent / 100);
	sprintf(szPercent, "%d%%", nPercent);
	D2WinTextBoxAddColorLineUTF(sgptPatchText, szPercent, 0);
}

void __fastcall MainMenusPatchUpdate(void)
{
	char szPercent[100];
	int nPercent;

	D2WinClearTextBox(sgptPatchText);
	nPercent = gptComInt->pfnGetProgress();
	if (nPercent > 100)
		nPercent = 100;
	D2WinImageSetCel(sgptPatchBall, D2WinImageGetCels(sgptPatchBall) * nPercent / 100);
	sprintf(szPercent, "%d%%", nPercent);
	if (sgptPatchText)
		D2WinTextBoxAddColorLineUTF(sgptPatchText, szPercent, 0);
}

void __fastcall MainMenusPatchReset(void)
{
	sgfPatchCancelled = FALSE;
}

BOOL __fastcall MainMenusPatchCancelled(void)
{
	return sgfPatchCancelled;
}

BOOL __stdcall MainMenusOnPatchCancel(_PARAMS *ptMsg)
{
	gptComInt->pfnCancelDownload();
	sgfPatchCancelled = TRUE;
	MainMenusOpen();
	return TRUE;
}

void __fastcall MainMenusOpen(void)
{
	char szVersion[32];
	void *ptBattleNet;
	void *ptOther;
	void *ptVersion;
	int nVersion;

	BNetLeave();
	gptParams->szServerIp[0] = 0;
	MainMenusBackground();
	if (FogIsExpansion())
	{
		sgptGatewayButton = MainMenusCreateChild(18);
		MainMenusShowGateway();
		ptBattleNet = MainMenusCreateChild(17);
		ptOther = MainMenusCreateChild(19);
		MainMenusCreateChild(16);
	}
	else
	{
		ptBattleNet = MainMenusCreateChild(10);

		sgptGatewayButton = MainMenusCreateChild(11);
		MainMenusShowGateway();
		MainMenusCreateChild(9);
		ptOther = MainMenusCreateChild(12);
	}
	if (D2WinArchiveNeedPlayDisc())
	{
		D2WinChildSetEnabled(ptBattleNet, FALSE);
		D2WinChildSetEnabled(ptOther, FALSE);
		D2WinChildSetEnabled(sgptGatewayButton, FALSE);
	}
	MainMenusCreateChild(13);
	MainMenusCreateChild(14);
	MainMenusCreateChild(15);
	ptVersion = MainMenusCreateChild(277);
#line 2556
	D2ASSERT(gptComInt != NULL);
	nVersion = gptComInt->pfnGetVersion();
	if (gptParams->bBuild)
	{
		int nBuild;

		nBuild = gptComInt->pfnGetVersionChar();
		SStrPrintf(szVersion, sizeof(szVersion), "v %d.%02d %d", nVersion / 100 + 1, nVersion % 100, nBuild);
	}
	else
		SStrPrintf(szVersion, sizeof(szVersion), "v %d.%02d", nVersion / 100 + 1, nVersion % 100);
	D2WinTextBoxAddColorLineUTF(ptVersion, szVersion, 0);
	MainMenusStartMusic();
}

void __fastcall MainMenusToCharSel(void)
{
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
}

static BOOL __stdcall MainMenusLoginFilter(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall MainMenusPasswordFilter(void *hEditBox, int nPos, char *pchKey);

BOOL __stdcall MainMenusAccountFilter(void *hEditBox, int nPos, char *pchKey)
{
	char ch;

	ch = *pchKey;
	switch (ch)
	{
	case '"':
	case '#':
	case '%':
	case '*':
	case ',':
	case '/':
	case '<':
	case '>':
	case '?':
	case '\\':
		return FALSE;
	default:
		if (ch <= ' ')
			return FALSE;
		return ch < 127;
	}
}

void __fastcall MainMenusOpenLogin(void)
{
	char szLast[1024];
	void *ptChild;
	BOOL fConnected;

	gf1002dfb8 = TRUE;
	fConnected = gptComInt->pfnIsConnected();
	if (fConnected)
	{
		if (BNetLoggedIn())
		{
			BNetLeave();
			fConnected = FALSE;
		}
	}
	if (!fConnected)
	{
		MainMenusOpen();
		if (!BNetConnect())
			return;
	}
	sgptLoginAccount = NULL;
	sgptLoginPassword = NULL;
	sgptLoginPasswordAgain = NULL;
	sgptLoginOk = NULL;
	MainMenusBackground();
	MainMenusCreateChild(21);
	MainMenusCreateChild(22);
	ptChild = MainMenusCreateChild(26);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5224));
	ptChild = MainMenusCreateChild(27);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5225));
	if (!FogIsExpansion())
	{
		ptChild = MainMenusCreateChild(31);
		D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5204), 0, 0, 0);
	}
	ptChild = MainMenusCreateChild(32);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5205), 0, 0, 0);
	sgptLoginAccount = MainMenusCreateChild(34);
	D2WinEditBoxSetMaxLength(sgptLoginAccount, 16);
	D2WinEditBoxSetKeyPostProc(sgptLoginAccount, MainMenusOnLoginChange);
	D2WinEditBoxSetKeyProc(sgptLoginAccount, MainMenusLoginFilter);
	sgptLoginPassword = MainMenusCreateChild(35);
	D2WinEditBoxSetMaxLength(sgptLoginPassword, 13);
	D2WinEditBoxSetKeyPostProc(sgptLoginPassword, MainMenusOnLoginChange);
	D2WinEditBoxSetKeyProc(sgptLoginPassword, MainMenusPasswordFilter);
	if (SRegLoadString("Diablo II", "Last BNet", 0, szLast, sizeof(szLast)))
	{
		D2WinEditBoxSetStringUTF(sgptLoginAccount, szLast);
		D2WinSetKeyFocus(sgptLoginPassword);
	}
	else
		D2WinSetKeyFocus(sgptLoginAccount);
	D2WinEditBoxSetTabNext(sgptLoginAccount, sgptLoginPassword);
	D2WinEditBoxSetTabNext(sgptLoginPassword, sgptLoginAccount);
	MainMenusCreateChild(36);
	MainMenusCreateChild(37);
	sgptLoginOk = MainMenusCreateChild(38);
	MainMenusCreateChild(39);
	MainMenusLoginCheck();
	if (sgfAccountHelp)
	{
		ptChild = MainMenusCreateChild(40);
		D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11106));
	}
	MainMenusStartMusic();
}

static BOOL __stdcall MainMenusLoginFilter(void *hEditBox, int nPos, char *pchKey)
{
	char ch;

	ch = *pchKey;
	switch (ch)
	{
	case '"':
	case '#':
	case '%':
	case '*':
	case ',':
	case '/':
	case '<':
	case '>':
	case '?':
	case '\\':
		return FALSE;
	default:
		if (ch <= ' ')
			return FALSE;
		return ch < 127;
	}
}

static BOOL __stdcall MainMenusPasswordFilter(void *hEditBox, int nPos, char *pchKey)
{
	return TRUE;
}


void __fastcall MainMenusSetAccountHelp(BOOL fShow)
{
	sgfAccountHelp = fShow;
}

BOOL __stdcall MainMenusOnTcpIpTimer(_PARAMS *ptMsg)
{
	const char *pszAddress;
	BOOL fNetwork;

	pszAddress = SafesockGetLocalAddress();
	D2WinClearTextBox(sgptTcpIpAddress);
	if (strcmp(pszAddress, "127.0.0.1") == 0)
	{
		D2WinTextBoxAddLineUnicode(sgptTcpIpAddress, StrGetStringByIndex(5124));
		D2WinChildSetEnabled(sgptTcpIpHost, FALSE);
		D2WinChildSetEnabled(sgptTcpIpJoin, FALSE);
		fNetwork = FALSE;
	}
	else
	{
		D2WinTextBoxAddLineUTF(sgptTcpIpAddress, pszAddress);
		D2WinChildSetEnabled(sgptTcpIpHost, TRUE);
		D2WinChildSetEnabled(sgptTcpIpJoin, TRUE);
		fNetwork = TRUE;
	}
	D2WinChildSetEnabled(sgptTcpIpLabel, fNetwork);
	return TRUE;
}

void __fastcall MainMenusOpenTcpIp(void)
{
	void *ptChild;

	gf1002dfb8 = TRUE;
	BNetLeave();
	MainMenusClear();
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusCreateChild(258);
	ptChild = MainMenusCreateChild(259);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5117));
	sgptTcpIpLabel = MainMenusCreateChild(260);
	D2WinTextBoxAddLineUnicode(sgptTcpIpLabel, StrGetStringByIndex(5121));
	sgptTcpIpHost = MainMenusCreateChild(262);
	sgptTcpIpJoin = MainMenusCreateChild(263);
	sgptTcpIpHostHelp = MainMenusCreateChild(264);
	D2WinTextBoxAddLineUnicode(sgptTcpIpHostHelp, StrGetStringByIndex(5122));
	sgptTcpIpJoinHelp = MainMenusCreateChild(265);
	D2WinTextBoxAddLineUnicode(sgptTcpIpJoinHelp, StrGetStringByIndex(5123));
	D2WinChildSetVisible(sgptTcpIpHostHelp, FALSE);
	D2WinChildSetVisible(sgptTcpIpJoinHelp, FALSE);
	ptChild = MainMenusCreateChild(266);
	D2WinSetEscapeButton(ptChild);
	sgptTcpIpTimer = MainMenusCreateChild(267);
	D2WinTimerDisableKey(sgptTcpIpTimer);
	D2WinTimerSetPeriodic(sgptTcpIpTimer);
	sgptTcpIpAddress = MainMenusCreateChild(261);
	MainMenusTcpIpShowAddress();
}

static void __fastcall MainMenusTcpIpShowAddress(void)
{
	const char *pszAddress;

	pszAddress = SafesockGetLocalAddress();
	D2WinClearTextBox(sgptTcpIpAddress);
	if (strcmp(pszAddress, "127.0.0.1") == 0)
	{
		D2WinTextBoxAddLineUnicode(sgptTcpIpAddress, StrGetStringByIndex(5124));
		D2WinChildSetEnabled(sgptTcpIpHost, FALSE);
		D2WinChildSetEnabled(sgptTcpIpJoin, FALSE);
		D2WinChildSetEnabled(sgptTcpIpLabel, FALSE);
		return;
	}
	D2WinTextBoxAddLineUTF(sgptTcpIpAddress, pszAddress);
	D2WinChildSetEnabled(sgptTcpIpHost, TRUE);
	D2WinChildSetEnabled(sgptTcpIpJoin, TRUE);
	D2WinChildSetEnabled(sgptTcpIpLabel, TRUE);
}

BOOL __stdcall MainMenusOnHostHover(_PARAMS *ptMsg)
{
	if (ptMsg->dwLParam)
		D2WinChildSetVisible(sgptTcpIpHostHelp, TRUE);
	else
		D2WinChildSetVisible(sgptTcpIpHostHelp, FALSE);
	return TRUE;
}

BOOL __stdcall MainMenusOnJoinHover(_PARAMS *ptMsg)
{
	if (ptMsg->dwLParam)
		D2WinChildSetVisible(sgptTcpIpJoinHelp, TRUE);
	else
		D2WinChildSetVisible(sgptTcpIpJoinHelp, FALSE);
	return TRUE;
}

void __fastcall MainMenusOpenNewAccount(void)
{
	void *ptChild;

	MainMenusBackground();
	MainMenusCreateChild(21);
	MainMenusCreateChild(22);
	MainMenusCreateChild(23);
	ptChild = MainMenusCreateChild(26);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5224));
	ptChild = MainMenusCreateChild(27);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5225));
	ptChild = MainMenusCreateChild(28);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(10834));
	if (!FogIsExpansion())
	{
		ptChild = MainMenusCreateChild(31);
		D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5222), 0, 0, 0);
	}
	ptChild = MainMenusCreateChild(32);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5223), 0, 0, 0);
	sgptLoginAccount = MainMenusCreateChild(84);
	D2WinEditBoxSetKeyProc(sgptLoginAccount, MainMenusNewAccountFilter);
	D2WinEditBoxSetMaxLength(sgptLoginAccount, 16);
	D2WinEditBoxSetStringUTF(sgptLoginAccount, BNET_ACCOUNT(gptParams));
	sgptLoginPassword = MainMenusCreateChild(85);
	D2WinEditBoxSetKeyProc(sgptLoginPassword, MainMenusPasswordFilter);
	D2WinEditBoxSetMaxLength(sgptLoginPassword, 13);
	D2WinEditBoxSetStringUTF(sgptLoginPassword, BNET_PASSWORD(gptParams));
	sgptLoginPasswordAgain = MainMenusCreateChild(86);
	D2WinEditBoxSetMaxLength(sgptLoginPasswordAgain, 13);
	if (*BNET_ACCOUNT(gptParams))
	{ if (*BNET_PASSWORD(gptParams))
		D2WinSetKeyFocus(sgptLoginPasswordAgain);
	else
		D2WinSetKeyFocus(sgptLoginPassword); }
	else D2WinSetKeyFocus(sgptLoginAccount);
	D2WinEditBoxSetTabNext(sgptLoginAccount, sgptLoginPassword);
	D2WinEditBoxSetTabNext(sgptLoginPassword, sgptLoginPasswordAgain);
	D2WinEditBoxSetTabNext(sgptLoginPasswordAgain, sgptLoginAccount);
	MainMenusCreateChild(87);
	MainMenusCreateChild(88);
}

static BOOL __stdcall MainMenusNewAccountFilter(void *hEditBox, int nPos, char *pchKey)
{
	char ch;

	ch = *pchKey;
	switch (ch)
	{
	case '"':
	case '#':
	case '%':
	case '*':
	case ',':
	case '/':
	case '<':
	case '>':
	case '?':
	case '\\':
		return FALSE;
	default:
		if (ch <= ' ')
			return FALSE;
		return ch < 127;
	}
}

static void __fastcall MainMenusSkyStill(void)
{
	void *ptChild;

	MainMenusClear();
	ptChild = MainMenusCreateChild(6);
	D2WinAnimImageSetAnimate(ptChild, 0);
	ptChild = MainMenusCreateChild(7);
	D2WinAnimImageSetAnimate(ptChild, 0);
	MainMenusCreateChild(8);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
}

BOOL __fastcall MainMenusOpenTerms(void)
{
	char szLanguage[128];
	char szPath[128];
	void *ptChild;
	void *ptText;
	HANDLE hFile;
	BYTE *pbFile;
	Unicode *pwszText;
	Unicode *pwszFree;
	DWORD dwSize;
	DWORD dwRead;
	int nCount;
	int nPos;
	int nStart;
	int nLen;
	int i;
	const Unicode *pwszError;

	sgfPatchCancelled = FALSE;
	MainMenusConnectBox();
	StrGetLanguageName(szLanguage, 2);
	SStrCopy(szPath, "tos-unicode_", sizeof(szPath));
	SStrAppend(szPath, szLanguage, sizeof(szPath));
	SStrAppend(szPath, ".txt", sizeof(szPath));
	gptComInt->pfnDownloadPatch(szPath, strlen(szPath));
	D2WinLoop(MainMenusTermsLoop);
	if (sgfPatchCancelled)
	{
		MainMenusDestroyBoxChildren();
		return FALSE;
	}
	if (!gptComInt->pfnIsConnected())
		goto failed;
	MainMenusDestroyBoxChildren();
	MainMenusSkyStill();
	MainMenusCreateChild(77);
	ptText = MainMenusCreateChild(78);
	hFile = SafesockCreateFile(szPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (hFile == INVALID_HANDLE_VALUE)
	{
failed:
		pwszError = StrGetStringByIndex(5347);
		MainMenusCancelBox(pwszError, MainMenusOpen, TRUE);
		return FALSE;
	}
	dwSize = GetFileSize(hFile, NULL);
#line 3124
	pbFile = (BYTE *)D2ALLOC2(dwSize);
	pwszFree = (Unicode *)pbFile;
	SafesockReadFile(hFile, pbFile, dwSize, &dwRead, 0);
	SafesockCloseHandle(hFile);
	SafesockDeleteFile(szPath);
	pwszText = NULL;
	if (dwSize == dwRead && dwSize > 2)
	{
		if (*(WORD *)pbFile == 65279)
		{
			pwszText = (Unicode *)(pbFile + 2);
			nCount = (dwSize - 2) / 2;
		}
		else if (*(WORD *)pbFile == 65534)
		{
			pwszText = (Unicode *)(pbFile + 2);
			nCount = (dwSize - 2) / 2;
			MainMenusSwapText(pwszText, nCount);
		}
		else
		{
#line 3154
			pwszText = (Unicode *)D2ALLOC2(dwSize * 2 + 1);
			Unicode::win2Unicode(pwszText, (const char *)pbFile, dwSize);
			D2FREE2(pbFile);
			pwszFree = pwszText;
			nCount = dwSize;
		}
	}
	else
		nCount = 0;
	nPos = 0;
	nStart = 0;
	while (nPos < nCount)
	{
		Unicode wszLine[200];
		int nChars;

		memset(wszLine, 0, sizeof(wszLine));
		nChars = 0;
		while (1)
		{
			if (nPos >= nCount)
				break;
			if (pwszText[nPos] == '\r' || pwszText[nPos] == '\n')
			{
				wszLine[nChars] = ' ';
				nChars = 200;
				nPos++;
			}
			else if (pwszText[nPos] != '\t')
			{
				wszLine[nChars++] = pwszText[nPos];
				nPos++;
			}
			else
			{
				nPos++;
				wszLine[nChars++] = ' ';
			}
			if ((int)D2WinFontGetTextWidth(wszLine) > 540)
			{
				nChars = Unicode::strlen(wszLine);
				while (nChars > 1 && !Unicode::isLineBreak(&pwszText[nStart], nChars))
					nChars--;
				nPos = nChars + nStart;
				wszLine[nChars] = 0;
				if (nChars && wszLine[nChars - 1] == ' ')
					wszLine[nChars - 1] = 0;
				break;
			}
			if (nChars >= 200)
				break;
		}
		nLen = Unicode::strlen(wszLine);
		for (i = 0; i < nLen; i++)
		{
			if (wszLine[i] != ' ')
			{
				D2WinTextBoxAddColorLineUnicode(ptText, wszLine, 0, 0, 0);
				break;
			}
		}
		nStart = nPos;
	}
#line 3227
	D2FREE2(pwszFree);
	D2WinTextBoxSetTop(ptText, 0);
	MainMenusCreateChild(79);
	MainMenusCreateChild(80);
	ptChild = MainMenusCreateChild(81);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5180), 0, 0, 0);
	MainMenusCreateChild(82);
	MainMenusCreateChild(83);
	return TRUE;
}

BOOL __stdcall MainMenusTermsLoop(DWORD dwPass)
{
	if (gptComInt->pfnGetProgress() == 101 || sgfPatchCancelled)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnTermsAgree(_PARAMS *ptMsg)
{
	MainMenusOpenNewAccount();
	return TRUE;
}

BOOL __stdcall MainMenusOnTermsUp(_PARAMS *ptMsg)
{
	void *hChild;
	int nTop;
	int i;

	hChild = NULL;
	for (i = 0; i <= sgnNumChildren; i++)
	{
		hChild = sgaptChildren[i];
		if (D2WinChildGetType(hChild) == D2WIN_TEXTBOX)
			break;
	}
#line 3279
	D2ASSERT(hChild != NULL);
	nTop = D2WinTextBoxGetTop(hChild);
	if (nTop > 0)
		D2WinTextBoxSetTop(hChild, nTop - 1);
	return TRUE;
}

BOOL __stdcall MainMenusOnTermsDown(_PARAMS *ptMsg)
{
	void *hChild;
	int i;

	hChild = NULL;
	for (i = 0; i <= sgnNumChildren; i++)
	{
		hChild = sgaptChildren[i];
		if (D2WinChildGetType(hChild) == D2WIN_TEXTBOX)
			break;
	}
#line 3302
	D2ASSERT(hChild != NULL);
	int nTop = D2WinTextBoxGetTop(hChild);
	D2WinTextBoxSetTop(hChild, nTop + 1);
	return TRUE;
}

void __fastcall MainMenusOpenClassSelectOld(void)
{
	D2WINCONTROL *ptChild;

	MainMenusClear();
	MainMenusLoadPalette(gszPaletteCharDat, gszPaletteCharPl2);
	MainMenusCreateBoxChild(177);
	ptChild = MainMenusCreateBoxChild(174);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5127), 0, 0, 0);
	MainMenusCreateBoxChild(182);
	MainMenusCreateBoxChild(181);
	MainMenusCreateBoxChild(180);
	MainMenusCreateBoxChild(183);
	MainMenusCreateBoxChild(184);
	MainMenusCreateBoxChild(179);
}

void __fastcall MainMenusOpenHardcore(void)
{
	D2WINCONTROL *ptChild;


	ptChild = MainMenusCreateBoxChild(205);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(206);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(207);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(208);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5303), 0, 0, 0);
}

BOOL __stdcall MainMenusOnHardcoreOk(_PARAMS *ptMsg)
{

	if (gptParams->bClass == 6 || gptParams->bClass == 5)
		gptParams->wCharFlags |= 32;
	if (geMode == LAUNCHMODE_OPENBATTLENET)
	{
		D2MCPClose();
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName);
		gptParams->bConnectMode = 4;
		sgnResult = 3;
		gptParams->dwGameFlags = 2052;
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_SINGLE)
	{
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName);
		gptParams->bConnectMode = 1;
		gptParams->dwGameType = 0;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		sgnResult = 1;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_TCPIP)
	{
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName);
		gptParams->bConnectMode = 3;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_BATTLENET)
		MainMenusCreateOnRealm();
	return TRUE;
}

BOOL __stdcall MainMenusOnHardcoreCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewCharOk(_PARAMS *ptMsg)
{
	char szPath[1024];
	DWORD dwSectorsPerCluster;
	DWORD dwBytesPerSector;
	DWORD dwFreeClusters;
	DWORD dwClusters;
	DWORD i;

	if (D2WinChildGetEnabled(sgptNewCharOk))
	{
		SafesockGetSavePath(szPath, 1024);
		for (i = 0; i < 1024; i++)
		{
			if (szPath[i] == '\\')
			{
				szPath[i + 1] = 0;
				break;
			}
		}
		dwSectorsPerCluster = 0;
		dwBytesPerSector = 0;
		dwFreeClusters = 0;
		dwClusters = 0;
		GetDiskFreeSpaceA(szPath, &dwSectorsPerCluster, &dwBytesPerSector, &dwFreeClusters, &dwClusters);
		if (dwBytesPerSector * dwFreeClusters * dwSectorsPerCluster < 5000)
		{
			MainMenusMessageBox(StrGetStringByIndex(5149), MainMenusToCharSel);
			return TRUE;
		}
		D2WinChildSetEnabled(sgptNewCharOk, FALSE);
		MainMenusNewChar();
	}
	return TRUE;
}

void __fastcall MainMenusOpenClassSelect(void)
{
	void *ptChild;

	MainMenusLoadClassCels();
	MainMenusClear();
	sgnClassHover = LAUNCHCLASS_NONE;
	sgnClass = LAUNCHCLASS_NONE;
	gptParams->wCharFlags = 0;
	MainMenusLoadPalette(gszPaletteCharDat, gszPaletteCharPl2);
	MainMenusCreateChild(177);
	sgptClassName = MainMenusCreateChild(197);
	sgptClassText = MainMenusCreateChild(198);
	ptChild = MainMenusCreateChild(174);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5127), 0, 0, 0);
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		sgptClassNote = MainMenusCreateChild(199);
		D2WinTextBoxSetLineSpacing(sgptClassNote, -6, 0);
		D2WinTextBoxAddColorLineUnicode(sgptClassNote, StrGetStringByIndex(5276), 1, 0, 0);
		D2WinTextBoxAddColorLineUnicode(sgptClassNote, StrGetStringByIndex(5277), 1, 0, 0);
	}
	D2WinSetEscapeButton(MainMenusCreateChild(175));
	sgptNameBox = MainMenusCreateChild(200);
	sgptNameLabel = MainMenusCreateChild(201);
	D2WinTextBoxAddColorLineUnicode(sgptNameLabel, StrGetStringByIndex(5125), 4, 0, 0);
	sgptNameEdit = MainMenusCreateChild(204);
	D2WinEditBoxSetMaxLength(sgptNameEdit, 16);
	D2WinEditBoxSetKeyProc(sgptNameEdit, MainMenusNameFilter);
	D2WinEditBoxSetKeyPostProc(sgptNameEdit, MainMenusOnNameChange);
	if (FogIsExpansion())
	{
		sgptExpansionLabel = MainMenusCreateChild(211);
		D2WinTextBoxAddColorLineUnicode(sgptExpansionLabel, StrGetStringByIndex(22731), 4, 0, 0);
		D2WinChildSetVisible(sgptExpansionLabel, FALSE);
		sgptExpansionBox = MainMenusCreateChild(212);
		D2WinChildSetVisible(sgptExpansionBox, FALSE);
		sgptExpansionBoxGrey = MainMenusCreateChild(213);
		D2WinChildSetVisible(sgptExpansionBoxGrey, FALSE);
		sgptHardcoreLabel = MainMenusCreateChild(189);
		D2WinTextBoxAddColorLineUnicode(sgptHardcoreLabel, StrGetStringByIndex(5126), 4, 0, 0);
		sgptHardcoreBox = MainMenusCreateChild(190);
		if (geMode == LAUNCHMODE_BATTLENET)
		{
			if (gfHardcoreAvailable)
			{
				sgptLadderLabel = MainMenusCreateChild(195);
				sgptLadderBox = MainMenusCreateChild(196);
			}
			else
			{
				sgptLadderLabel = MainMenusCreateChild(193);
				sgptLadderBox = MainMenusCreateChild(194);
			}
		}
	}
	else
	{
		sgptHardcoreLabel = MainMenusCreateChild(202);
		D2WinTextBoxAddColorLineUnicode(sgptHardcoreLabel, StrGetStringByIndex(5126), 4, 0, 0);
		sgptHardcoreBox = MainMenusCreateChild(203);
		if (geMode == LAUNCHMODE_BATTLENET)
		{
			if (gfHardcoreAvailable)
			{
				sgptLadderLabel = MainMenusCreateChild(193);
				sgptLadderBox = MainMenusCreateChild(194);
			}
			else
			{
				sgptLadderLabel = MainMenusCreateChild(191);
				sgptLadderBox = MainMenusCreateChild(192);
			}
		}
	}
	if (geMode == LAUNCHMODE_BATTLENET)
		D2WinTextBoxAddColorLineUnicode(sgptLadderLabel, StrGetStringByIndex(10927), 4, 0, 0);
	sgptNewCharOk = MainMenusCreateChild(176);
	if (!gfHardcoreAvailable)
	{
		D2WinChildSetEnabled(sgptHardcoreBox, FALSE);
		D2WinChildSetEnabled(sgptHardcoreLabel, FALSE);
	}
	D2WinChildSetVisible(sgptNameBox, FALSE);
	D2WinChildSetVisible(sgptNameLabel, FALSE);
	D2WinChildSetVisible(sgptHardcoreLabel, FALSE);
	D2WinChildSetVisible(sgptHardcoreBox, FALSE);
	D2WinChildSetVisible(sgptNameEdit, FALSE);
	D2WinChildSetVisible(sgptNewCharOk, FALSE);
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		D2WinChildSetVisible(sgptLadderLabel, FALSE);
		D2WinChildSetVisible(sgptLadderBox, FALSE);
	}
	sgaptHero[0] = MainMenusCreateChild(182);
	if (FogIsExpansion())
	{
		sgaptHero[3] = MainMenusCreateChild(186);
		sgaptHero[4] = MainMenusCreateChild(187);
		sgaptHero[1] = MainMenusCreateChild(181);
		sgaptHero[6] = MainMenusCreateChild(209);
		sgaptHero[2] = MainMenusCreateChild(188);
		sgaptHero[5] = MainMenusCreateChild(210);
		MainMenusCreateChild(178);
	}
	else
	{
		sgaptHero[1] = MainMenusCreateChild(181);
		sgaptHero[3] = MainMenusCreateChild(183);
		sgaptHero[2] = MainMenusCreateChild(180);
		sgaptHero[4] = MainMenusCreateChild(184);
		MainMenusCreateChild(179);
	}
	MainMenusNameCheck();
}

static BOOL __stdcall MainMenusNameFilter(void *hEditBox, int nPos, char *pchKey)
{
	char szName[32];
	int i;
	char ch;

	ch = *pchKey;
	if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
		return TRUE;
	if (ch != '-' && ch != '_')
		return FALSE;
	if (nPos)
	{
		const Unicode *pwszEdit = D2WinEditBoxGetString(hEditBox);
		Unicode::toUtf(szName, pwszEdit, 32);
		for (i = 0; szName[i]; i++)
		{
			if (szName[i] == '-' || szName[i] == '_')
				return FALSE; }
		return TRUE; }
	return FALSE;
}

static BOOL __stdcall MainMenusOnNameChange(_PARAMS *ptMsg)
{
	MainMenusNameCheck();
	return TRUE;
}

static void __fastcall MainMenusNameCheck(void)
{
	char szName[32];
	const Unicode *pwszName;
	BOOL fUsable;
	int nLength;

	pwszName = D2WinEditBoxGetString(sgptNameEdit);
	fUsable = FALSE;
	if (pwszName)
	{
		nLength = Unicode::strlen(pwszName);
		Unicode::toUtf(szName, pwszName, 32);
		if (nLength >= 2 && nLength < 16 && szName[nLength - 1] != '_' && szName[0] != '_' && szName[nLength - 1] != '-' && szName[0] != '-')
			fUsable = TRUE;
	}
	D2WinChildSetEnabled(sgptNewCharOk, fUsable);
}

static BOOL __stdcall MainMenusOnLoginChange(_PARAMS *ptMsg)
{
	MainMenusLoginCheck();
	return TRUE;
}



static void __fastcall MainMenusLoginCheck(void)
{
	const Unicode *pwszAccount;
	const Unicode *pwszPassword;
	BOOL fUsable;
	int nAccount;
	int nPassword;

	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	fUsable = FALSE;
	if (pwszAccount && pwszPassword)
	{
		nAccount = Unicode::strlen(pwszAccount);
		nPassword = Unicode::strlen(pwszPassword);
		if (nAccount >= 1 && nAccount <= 50 && nPassword >= 1 && nPassword <= 13)
			fUsable = TRUE;
	}
	if (sgptLoginOk)
		D2WinChildSetEnabled(sgptLoginOk, fUsable);
}

BOOL __stdcall MainMenusOnHardcoreBox(_PARAMS *ptMsg)
{
	gptParams->wCharFlags ^= 4;
	return TRUE;
}


static BOOL __stdcall MainMenusOnLadderBox(_PARAMS *ptMsg)
{
	gptParams->wCharFlags ^= 64;
	return TRUE;
}

BOOL __stdcall MainMenusOnExpansionBox(_PARAMS *ptMsg)
{
	if (!FogIsExpansion())
		return FALSE;
	gptParams->wCharFlags ^= 32;
	return TRUE;
}

BOOL __stdcall MainMenusOnHero(_PARAMS *ptMsg)
{
	int eState;
	int nPrevious;
	int nClass;
	int i;

	eState = D2WinAnimImageGetState(ptMsg->window);
	if (FogIsExpansion())
	{
		for (i = 0; i < 7; i++)
		{
			if (!D2WinAnimImageDeselect(sgaptHero[i]))
				return FALSE;
		}
	}
	else
	{
		for (i = 0; i < 5; i++)
		{
			if (!D2WinAnimImageDeselect(sgaptHero[i]))
				return FALSE;
		}
	}
	nPrevious = sgnClass;
	nClass = LAUNCHCLASS_NONE;
	sgnClass = LAUNCHCLASS_NONE;
	if (nPrevious != LAUNCHCLASS_NONE)
	{
		D2SoundFastFadeAll();
		switch (nPrevious)
		{
		case LAUNCHCLASS_AMAZON:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\amazon deselect.wav");
			break;
		case LAUNCHCLASS_BARBARIAN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\barbarian deselect.wav");
			break;
		case LAUNCHCLASS_PALADIN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\paladin deselect.wav");
			break;
		case LAUNCHCLASS_NECROMANCER:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\necromancer deselect.wav");
			break;
		case LAUNCHCLASS_SORCERESS:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\sorceress deselect.wav");
			break;
		case LAUNCHCLASS_DRUID:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\druid deselect.wav");
			break;
		case LAUNCHCLASS_ASSASSIN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\assassin deselect.wav");
			break;
		}
	}
	if (ptMsg->window == sgaptHero[0])
	{
		nClass = LAUNCHCLASS_BARBARIAN;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4007, 5130);
	}
	else if (ptMsg->window == sgaptHero[1])
	{
		nClass = LAUNCHCLASS_NECROMANCER;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4009, 5129);
	}
	else if (ptMsg->window == sgaptHero[2])
	{
		nClass = LAUNCHCLASS_AMAZON;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4011, 5128);
	}
	else if (ptMsg->window == sgaptHero[3])
	{
		nClass = LAUNCHCLASS_SORCERESS;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4010, 5131);
	}
	else if (ptMsg->window == sgaptHero[4])
	{
		nClass = LAUNCHCLASS_PALADIN;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4008, 5132);
	}
	else if (ptMsg->window == sgaptHero[5])
	{
		nClass = LAUNCHCLASS_DRUID;
		if (FogIsExpansion() && sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 10097, 22518);
	}
	else if (ptMsg->window == sgaptHero[6])
	{
		nClass = LAUNCHCLASS_ASSASSIN;
		if (FogIsExpansion() && sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 10098, 22519);
	}
	if (nClass != nPrevious && eState == ANIMSTATE_OVER)
	{
		switch (nClass)
		{
		case LAUNCHCLASS_AMAZON:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\amazon select.wav");
			break;
		case LAUNCHCLASS_BARBARIAN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\barbarian select.wav");
			break;
		case LAUNCHCLASS_PALADIN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\paladin select.wav");
			break;
		case LAUNCHCLASS_NECROMANCER:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\necromancer select.wav");
			break;
		case LAUNCHCLASS_SORCERESS:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\sorceress select.wav");
			break;
		case LAUNCHCLASS_ASSASSIN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\assassin select.wav");
			break;
		case LAUNCHCLASS_DRUID:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\druid select.wav");
			break;
		}
	}
	if (eState != ANIMSTATE_SELECTING && eState != ANIMSTATE_SELECTED && eState != ANIMSTATE_DESELECTING)
		sgnClass = nClass;
	MainMenusSetClass((BYTE)sgnClass);
	if (sgnClass == LAUNCHCLASS_NONE && eState != ANIMSTATE_OVER)
	{
		D2WinChildSetVisible(sgptNameBox, FALSE);
		D2WinChildSetVisible(sgptNameLabel, FALSE);
		D2WinChildSetVisible(sgptHardcoreLabel, FALSE);
		D2WinChildSetVisible(sgptHardcoreBox, FALSE);
		D2WinChildSetVisible(sgptNameEdit, FALSE);
		D2WinChildSetVisible(sgptNewCharOk, FALSE);
		if (geMode == LAUNCHMODE_BATTLENET)
		{
			D2WinChildSetVisible(sgptLadderLabel, FALSE);
			D2WinChildSetVisible(sgptLadderBox, FALSE);
		}
		if (FogIsExpansion())
		{
			D2WinChildSetVisible(sgptExpansionLabel, FALSE);
			D2WinChildSetVisible(sgptExpansionBox, FALSE);
			D2WinChildSetVisible(sgptExpansionBoxGrey, FALSE);
		}
		D2WinSetKeyFocus(0);

		if (geMode == LAUNCHMODE_BATTLENET)
			D2WinChildSetVisible(sgptClassNote, TRUE);
	}
	else
	{
		D2WinChildSetVisible(sgptNameBox, TRUE);
		D2WinChildSetVisible(sgptNameLabel, TRUE);
		if (gfHardcoreAvailable)
		{
			D2WinChildSetVisible(sgptHardcoreLabel, TRUE);
			D2WinChildSetVisible(sgptHardcoreBox, TRUE);
		}
		if (geMode == LAUNCHMODE_BATTLENET)
		{
			D2WinChildSetVisible(sgptLadderLabel, TRUE);
			D2WinChildSetVisible(sgptLadderBox, TRUE);
		}
		D2WinChildSetVisible(sgptNameEdit, TRUE);
		D2WinSetKeyFocus(sgptNameEdit);
		D2WinChildSetVisible(sgptNewCharOk, TRUE);
		if (geMode == LAUNCHMODE_BATTLENET)
			D2WinChildSetVisible(sgptClassNote, FALSE);
	}

	if (FogIsExpansion())
	{
		if (sgnClass == LAUNCHCLASS_ASSASSIN || sgnClass == LAUNCHCLASS_DRUID)
		{
			D2WinChildSetVisible(sgptExpansionLabel, TRUE);
			D2WinChildSetVisible(sgptExpansionBox, FALSE);
			D2WinChildSetVisible(sgptExpansionBoxGrey, TRUE);
			gptParams->wCharFlags |= 32;
		}
		else if (sgnClass != LAUNCHCLASS_NONE)
		{
			D2WinChildSetVisible(sgptExpansionLabel, TRUE);
			D2WinChildSetVisible(sgptExpansionBox, TRUE);
			D2WinChildSetVisible(sgptExpansionBoxGrey, FALSE);
			D2WinButtonSetPressed(sgptExpansionBox, TRUE);
			gptParams->wCharFlags |= 32;
		}
	}

	if (geMode == LAUNCHMODE_BATTLENET)
	{
		D2WinButtonSetPressed(sgptLadderBox, TRUE);
		gptParams->wCharFlags |= 64;
	}
	return TRUE;
}

BOOL __fastcall MainMenusClassDescribe(BOOL fOver, int nClass, int nNameString, int nTextString)
{
	if (sgnClass != LAUNCHCLASS_NONE)
		return TRUE;
	if (fOver)
	{
		D2WinClearTextBox(sgptClassName);
		D2WinTextBoxAddColorLineUnicode(sgptClassName, StrGetStringByIndex(nNameString), 0, 0, 0);
		D2WinClearTextBox(sgptClassText);
		D2WinTextBoxAddColorLineUnicode(sgptClassText, StrGetStringByIndex(nTextString), 0, 0, 0);
		sgnClassHover = nClass;
		return TRUE;
	}
	if (sgnClassHover == nClass)
	{
		D2WinClearTextBox(sgptClassName);
		D2WinClearTextBox(sgptClassText);
	}
	return TRUE;
}

BOOL __stdcall MainMenusOnHoverSorceress(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_SORCERESS, 4010, 5131);
}

BOOL __stdcall MainMenusOnHoverAmazon(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_AMAZON, 4011, 5128);
}

BOOL __stdcall MainMenusOnHoverAssassin(_PARAMS *ptMsg)
{
	if (!FogIsExpansion())
		return FALSE;
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_ASSASSIN, 10098, 22519);
}

BOOL __stdcall MainMenusOnHoverDruid(_PARAMS *ptMsg)
{
	if (!FogIsExpansion())
		return FALSE;
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_DRUID, 10097, 22518);
}

BOOL __stdcall MainMenusOnHoverNecromancer(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_NECROMANCER, 4009, 5129);
}

BOOL __stdcall MainMenusOnHoverBarbarian(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_BARBARIAN, 4007, 5130);
}

BOOL __stdcall MainMenusOnHoverPaladin(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_PALADIN, 4008, 5132);
}

void __cdecl MainMenusQuit(void)
{
	sgnResult = 0;
}

static __inline void MainMenusAddShard(D2LAUNCHSHARD *ptShard)
{
	int i;

#line 4339
	D2ASSERT(sgptShardArray);
	for (i = 0; i < sgnShardListSize; i++)
	{
		if (!sgptShardArray[i])
		{
			sgptShardArray[i] = ptShard;
			break;
		}
	}
}

BOOL __fastcall MainMenusFreeShards(void)
{
	int i;

	if (sgptShardArray)
	{
		for (i = 0; i < sgnShardListSize; i++)
		{
			if (sgptShardArray[i])
			{
#line 4365
				D2ASSERT(sgptShardArray[i]->pszDescription);
				D2FREE2(sgptShardArray[i]->pszDescription);
#line 4367
				D2ASSERT(sgptShardArray[i]->pszName);
				D2FREE2(sgptShardArray[i]->pszName);
#line 4370
				D2FREE2(sgptShardArray[i]);
			}
		}
#line 4373
		D2FREE2(sgptShardArray);
		sgptShardArray = NULL;
	}
	return TRUE;
}

int __cdecl MainMenusCompareShards(const void *pvFirst, const void *pvSecond)
{
	return strcmp((*(D2LAUNCHSHARD * const *)pvFirst)->pszName, (*(D2LAUNCHSHARD * const *)pvSecond)->pszName);
}

int __fastcall MainMenusGetShardCount(void)
{
	return sgnShardListSize;
}

const char * __fastcall MainMenusGetShardName(int index)
{
#line 4400
	D2ASSERT(sgptShardArray[index]);
	return sgptShardArray[index]->pszName;
}

/* FIT (name ours): nothing calls it and the linker drops it, so it has no witness in 1.10 itself; taken from 1.14d, which still
   has it at 0x430b80. The asserts of its neighbours leave room for it here, and 1.09d's file is identical with it, too */
const char * __fastcall MainMenusGetShardDescription(int index)
{
#line 4406
	D2ASSERT(sgptShardArray[index]);
	return sgptShardArray[index]->pszDescription;
}

void __fastcall MainMenusLoadShards(void)
{
	D2LAUNCHSHARD *ptShard;
	const char *pb;
	int nCount;
	int nSize;
	int i;

	MainMenusWaitBox();
	D2WinLoop(MainMenusLoopOnce);
	if (gptComInt)
		sgptRealmList = gptComInt->pfnRequestRealmList(NULL);
	MainMenusDestroyBoxChildren();
	if (!sgptRealmList)
	{
		sgnShardListSize = -1;
		return;
	}
	sgnShardListSize = sgptRealmList->nCount;
#line 4437
	D2ASSERT(sgnShardListSize < 512);
	pb = sgptRealmList->abEntries;
	MainMenusFreeShards();
	nCount = MainMenusGetShardCount();
	if (!nCount)
		return;
	nSize = nCount * sizeof(D2LAUNCHSHARD *);
#line 4448
	sgptShardArray = (D2LAUNCHSHARD **)D2ALLOC2(nSize);
	memset(sgptShardArray, 0, nSize);
	for (i = 0; i < nCount; i++)
	{
#line 4454
		ptShard = (D2LAUNCHSHARD *)D2ALLOC2(sizeof(D2LAUNCHSHARD));
		pb += sizeof(DWORD);
		nSize = strlen(pb) + 1;
#line 4467
		ptShard->pszName = (char *)D2ALLOC2(nSize);
		SStrCopy(ptShard->pszName, pb, nSize);
		pb += nSize;
		nSize = strlen(pb) + 1;
#line 4472
		ptShard->pszDescription = (char *)D2ALLOC2(nSize);
		SStrCopy(ptShard->pszDescription, pb, nSize);
		pb += nSize;
		MainMenusAddShard(ptShard);
	}
	qsort(sgptShardArray, sgnShardListSize, sizeof(D2LAUNCHSHARD *), MainMenusCompareShards);
}

BOOL __stdcall MainMenusLoop(DWORD dwPass)
{
	return TRUE;
}

static void __fastcall MainMenusLoadCels(void)
{
	char szPath[260];

	wsprintfA(szPath, "%s\\UI\\FrontEnd\\blizno", "DATA\\GLOBAL");
	sghCelBlizno = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\UI\\FrontEnd\\trademarkscreenEXP", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\UI\\FrontEnd\\trademark", "DATA\\GLOBAL");
	sghCelTrademark = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\CURSOR\\ohand", "DATA\\GLOBAL");
	sghCelCursor = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\Diablo2", "DATA\\GLOBAL");
	sghCelDiablo2 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoBlackLeft", "DATA\\GLOBAL");
	sghCelLogoBlackLeft = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoFireLeft", "DATA\\GLOBAL");
	sghCelLogoFireLeft = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoBlackRight", "DATA\\GLOBAL");
	sghCelLogoBlackRight = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoFireRight", "DATA\\GLOBAL");
	sghCelLogoFireRight = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\gameselectscreenEXP", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\TitleScreen", "DATA\\GLOBAL");
	sghCelTitleScreen = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\ui\\CharSelect\\creditsbckgexpand", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\ui\\CharSelect\\creditsbckg", "DATA\\GLOBAL");
	sghCelCreditsBckg = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\WideButtonBlank", "DATA\\GLOBAL");
	sghCelWideButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\WideButtonBlank02", "DATA\\GLOBAL");
	sghCelWideButton02 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\NarrowButtonBlank", "DATA\\GLOBAL");
	sghCelNarrowButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\GWListBox", "DATA\\GLOBAL");
	sghCelGWListBox = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
	{
		wsprintfA(szPath, "%s\\ui\\CharSelect\\Realmselectbutton", "DATA\\GLOBAL");
		sghCelRealmSelectButton = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\CharSelect\\TallButtonBlank", "DATA\\GLOBAL");
		sghCelTallButton = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\CharSelect\\characterselectscreenEXP", "DATA\\GLOBAL");
		sghCelCharSelectBckgExp = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\CinematicsSelectionEXP", "DATA\\GLOBAL");
		sghCelCinematicsSelectionExp = D2WinArchiveLoadCel(szPath, 0);
	}
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\MediumButtonBlank", "DATA\\GLOBAL");
	sghCelMediumButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\ShortButtonBlank", "DATA\\GLOBAL");
	sghCelShortButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\textbox2", "DATA\\GLOBAL");
	sghCelTextBox2 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\3WideButtonBlank", "DATA\\GLOBAL");
	sghCel3WideButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\TermsofUseBckg", "DATA\\GLOBAL");
	sghCelTermsOfUseBckg = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\charselectbckg", "DATA\\GLOBAL");
	ghCelCharSelectBckg = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\DifficultyLevels", "DATA\\GLOBAL");
	sghCelDifficultyLevels = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\CinematicsSelection", "DATA\\GLOBAL");
	sghCelCinematicsSelection = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\charselectbox", "DATA\\GLOBAL");
	sghCelCharSelectBox = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\charselectboxgrey", "DATA\\GLOBAL");
	sghCelCharSelectBoxGrey = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\CreateNewCharImage", "DATA\\GLOBAL");
	sghCelCreateNewChar = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOK", "DATA\\GLOBAL");
	sghCelPopUpOk = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUp_340x224", "DATA\\GLOBAL");
	sghCelPopUp340x224 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpWide", "DATA\\GLOBAL");
	sghCelPopUpWide = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpLargest", "DATA\\GLOBAL");
	sghCelPopUpLargest = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\TileableDialog", "DATA\\GLOBAL");
	sghCelTileableDialog = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOK2", "DATA\\GLOBAL");
	sghCelPopUpOk2 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOKCancel", "DATA\\GLOBAL");
	sghCelPopUpOkCancel = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOKCancel2", "DATA\\GLOBAL");
	sghCelPopUpOkCancel2 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\OkCancelButtonBlank", "DATA\\GLOBAL");
	sghCelOkCancelButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\CancelButtonBlank", "DATA\\GLOBAL");
	sghCelCancelButton = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\selectchararrows", "DATA\\GLOBAL");
	sghCelSelectCharArrows = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\ui\\CharSelect\\Realmselect", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\CurRealm", "DATA\\GLOBAL");
	sghCelCurRealm = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\ui\\CharSelect\\RealmSelectbuttonthin", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\NarrowButtonBlank02", "DATA\\GLOBAL");
	sghCelNarrowButton02 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\password", "DATA\\GLOBAL");
	sghCelPassword = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\realmbckg", "DATA\\GLOBAL");
	sghCelRealmBckg = D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\FRONTEND\\joingamescrollbars", "DATA\\GLOBAL");
	sghCelJoinGameScrollbars = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\UI\\FrontEnd\\tcpipscreen", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\UI\\FrontEnd\\tcpipbckg", "DATA\\GLOBAL");
	sghCelTcpIpBckg = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\IPAddressBox", "DATA\\GLOBAL");
	sghCelIpAddressBox = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\downloadpatchbckg", "DATA\\GLOBAL");
	sghCelDownloadPatchBckg = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\downloadpatchball2", "DATA\\GLOBAL");
	sghCelDownloadPatchBall = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\EditTextBoxWide", "DATA\\GLOBAL");
	sghCelTextBox300 = D2WinArchiveLoadCel(szPath, 0);
}

int __fastcall MainMenusMain(INIT_PARAMS *ptParams)
{
	BOOL fCharacters;
	BYTE bFirst;

	gptParams = ptParams;
	D2WinCreateParent();
	if (!StrNewTable(D2WinArchiveGetArchive(), NULL, FogIsExpansion()))
	{
#line 4654
		D2ASSERT(0);
	}
	MainMenusLoadCels();
	D2WinSetCursor(sghCelCursor);
	gptParams->abChannel[0] = 0;
	gptParams->abFirstChannel[0] = 0;
	gptParams->szGameName[0] = 0;
	gptParams->bGamePassword = 0;
	if (geMode != LAUNCHMODE_TCPIP)
		gptParams->szServerIp[0] = 0;
	D2SoundFastInit();
	D2SoundFastLoad("data\\global\\sfx\\cursor\\button.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\amazon select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\amazon deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\barbarian select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\barbarian deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\paladin select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\paladin deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\necromancer select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\necromancer deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\sorceress select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\sorceress deselect.wav");
	if (FogIsExpansion())
	{
		D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\druid select.wav");
		D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\druid deselect.wav");
		D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\assassin select.wav");
		D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\assassin deselect.wav");
	}
	gptComInt = (D2COMINT *)ptParams->dwComInt;
	bFirst = gptParams->bConnectMode;
	if (bFirst == 2)
	{
		fCharacters = gptComInt->pfnIsConnected();
		if (fCharacters)
		{
			geMode = LAUNCHMODE_BATTLENET;
			D2WinResizeWindow(1);
			CharSelOpen();
		}
		else
		{
			geMode = LAUNCHMODE_BATTLENET;
			D2WinResizeWindow(1);
			MainMenusOpenLogin();
		}
	}
	else if (bFirst == 4)
	{
		fCharacters = gptComInt->pfnIsConnected();
		if (fCharacters)
		{
			geMode = LAUNCHMODE_OPENBATTLENET;
			D2WinResizeWindow(1);
			CharSelOpen();
		}
		else
		{
			geMode = LAUNCHMODE_OPENBATTLENET;
			D2WinResizeWindow(1);
			MainMenusOpenLogin();
		}
	}
	else if (bFirst == 3)
	{
		BNetLoadProvider(gptParams);
		geMode = LAUNCHMODE_TCPIP;
		D2WinResizeWindow(1);
		MainMenusOpenTcpIp();
	}
	else
	{
		BNetLoadProvider(gptParams);
		if (gptParams->bSkipToBnet)
		{
			DWORD dwSkipToOpen;

			dwSkipToOpen = 0;
			SRegLoadValue("Diablo II", "Skip To Open", 0, &dwSkipToOpen);
			gptParams->bSkipToBnet = 0;
			gptParams->bShownLogo = 1;
			D2WinResizeWindow(1);
			geMode = dwSkipToOpen ? LAUNCHMODE_OPENBATTLENET : LAUNCHMODE_BATTLENET;
			MainMenusOpenLogin();
		}
		else
		{
			if (!gptParams->bShownLogo)
			{
				geMode = LAUNCHMODE_SINGLE;
				D2WinResizeWindow(1);
				MainMenusLogo();
				gptParams->bShownLogo = 1;
			}
			else
			{
				geMode = LAUNCHMODE_SINGLE;
				D2WinResizeWindow(1);
				MainMenusOpen();
			}
		}
	}
	D2WinSetQuitCallback(MainMenusQuit);
	D2WinLoop(MainMenusLoop);
	D2SoundFastFadeAll();
	while (D2SoundFastIsPlaying())
		Sleep(0);
	D2SoundFastShutdown();
	MainMenusClear();
	MainMenusFreeCels();
	StrDeleteTable();
	memset(BNET_PASSWORD(gptParams), 0, 24);
	D2WinCloseParent();
	return sgnResult;
}

static void __fastcall MainMenusFreeCels(void)
{
	int i;

	D2WinArchiveFreeCel(sghCelBlizno);
	D2WinArchiveFreeCel(sghCelTrademark);
	D2WinArchiveFreeCel(sghCel1002ddc8);
	D2WinArchiveFreeCel(sghCelCursor);
	D2WinArchiveFreeCel(sghCelDiablo2);
	D2WinArchiveFreeCel(sghCelLogoBlackLeft);
	D2WinArchiveFreeCel(sghCelLogoFireLeft);
	D2WinArchiveFreeCel(sghCelLogoBlackRight);
	D2WinArchiveFreeCel(sghCelLogoFireRight);
	D2WinArchiveFreeCel(sghCelTitleScreen);
	D2WinArchiveFreeCel(sghCelCreditsBckg);
	D2WinArchiveFreeCel(sghCelWideButton);
	D2WinArchiveFreeCel(sghCelWideButton02);
	D2WinArchiveFreeCel(sghCelNarrowButton);
	D2WinArchiveFreeCel(sghCelGWListBox);
	if (FogIsExpansion())
	{
		D2WinArchiveFreeCel(sghCelRealmSelectButton);
		D2WinArchiveFreeCel(sghCelTallButton);
		D2WinArchiveFreeCel(sghCelCharSelectBckgExp);
		D2WinArchiveFreeCel(sghCelCinematicsSelectionExp);
	}
	D2WinArchiveFreeCel(sghCelMediumButton);
	D2WinArchiveFreeCel(sghCelShortButton);
	D2WinArchiveFreeCel(sghCelTextBox2);
	D2WinArchiveFreeCel(sghCel3WideButton);
	D2WinArchiveFreeCel(sghCelTermsOfUseBckg);
	D2WinArchiveFreeCel(ghCelCharSelectBckg);
	D2WinArchiveFreeCel(sghCelDifficultyLevels);
	D2WinArchiveFreeCel(sghCelCinematicsSelection);
	D2WinArchiveFreeCel(sghCelCharSelectBox);
	D2WinArchiveFreeCel(sghCelCharSelectBoxGrey);
	D2WinArchiveFreeCel(sghCelPopUpOk);
	D2WinArchiveFreeCel(sghCelPopUp340x224);
	D2WinArchiveFreeCel(sghCelPopUpWide);
	D2WinArchiveFreeCel(sghCelPopUpLargest);
	D2WinArchiveFreeCel(sghCelTileableDialog);
	D2WinArchiveFreeCel(sghCelPopUpOk2);
	D2WinArchiveFreeCel(sghCelPopUpOkCancel);
	D2WinArchiveFreeCel(sghCelPopUpOkCancel2);
	D2WinArchiveFreeCel(sghCelOkCancelButton);
	D2WinArchiveFreeCel(sghCelCancelButton);
	D2WinArchiveFreeCel(sghCelSelectCharArrows);
	D2WinArchiveFreeCel(sghCelCurRealm);
	D2WinArchiveFreeCel(sghCelNarrowButton02);
	D2WinArchiveFreeCel(sghCelPassword);
	D2WinArchiveFreeCel(sghCelCreateNewChar);
	if (sghCel1002ddec)
	{
		D2WinArchiveFreeCel(sghCel1002ddec);
		sghCel1002ddec = NULL;
		D2WinArchiveFreeCel(sghCel1002ddf0);
		D2WinArchiveFreeCel(sghCel1002de00);
		D2WinArchiveFreeCel(sghCel1002de54);
		D2WinArchiveFreeCel(sghCel1002de58);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002de74[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002de88[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002de9c[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002deb0[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002dec4[i]);
		for (i = 0; i < 3; i++)
			D2WinArchiveFreeCel(sgahCel1002df08[i]);
		for (i = 0; i < 3; i++)
			D2WinArchiveFreeCel(sgahCel1002def4[i]);
		D2WinArchiveFreeCel(sghCel1002df1c);
		D2WinArchiveFreeCel(sghCel1002df30);
		if (FogIsExpansion())
		{
			for (i = 0; i < 5; i++)
				D2WinArchiveFreeCel(sgahCelAssassin[i]);
			for (i = 0; i < 5; i++)
				D2WinArchiveFreeCel(sgahCelDruid[i]);
			D2WinArchiveFreeCel(sghCelExpansionBox);
		}
	}
	D2WinArchiveFreeCel(sghCelRealmBckg);
	D2WinArchiveFreeCel(sghCelJoinGameScrollbars);
	D2WinArchiveFreeCel(sghCelTcpIpBckg);
	D2WinArchiveFreeCel(sghCelIpAddressBox);
	D2WinArchiveFreeCel(sghCelDownloadPatchBckg);
	D2WinArchiveFreeCel(sghCelDownloadPatchBall);
	D2WinArchiveFreeCel(sghCelTextBox300);
}

void __fastcall MainMenusFlushInput(void);
static void __fastcall MainMenusPlayIntro(void);


static BOOL __fastcall MainMenusFirstStart(void)
{
	char szValue[100];

	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
		return FALSE;
	sprintf(szValue, "%d.%d.%d.%d", 216, 148, 246, 34);
	SRegSaveString("Diablo II", "Aux Battle.net", 0, szValue);
	return TRUE;
}


static BOOL __fastcall MainMenusExpansionIntroDue(void)
{
	char szValue[100];

	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
	{
		int nFirst;
		int nSecond;
		int nThird;
		DWORD dwFilms;

		dwFilms = 34;
		sscanf(szValue, "%d.%d.%d.%d", &nFirst, &nSecond, &nThird, &dwFilms);
		if (dwFilms & 16)
		{
			if (dwFilms & 128)
				return FALSE;
			return TRUE;
		}
	}
	return FALSE;
}

static void __fastcall MainMenusPlayExpansionIntro(void);

static void __fastcall MainMenusLogo(void)
{
#line 2257
	D2ASSERT(!gptParams->bShownLogo);
	D2WinShowCursor(FALSE);
	MainMenusClear();
	MainMenusFlushInput();
	if (D2WinCutsceneCreateWindow())
	{
		if (!CpuIsSlow())
		{
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\New_BLIZ640x480.bik", 0, 0);
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\BlizNorth640x480.bik", 0, 0);
		}
		else
		{
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\New_BLIZ640x240.bik", 2, 0);
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\BlizNorth640x240.bik", 2, 0);
		}
		if (MainMenusFirstStart())
			MainMenusPlayIntro();
		else if (FogIsExpansion() && MainMenusExpansionIntroDue())
			MainMenusPlayExpansionIntro();
	}
	D2WinCutsceneCloseWindow(TRUE);
	MainMenusTitle();
}

static void __fastcall MainMenusPlayExpansionIntro(void)
{
	char szPath[260];
	char szValue[100];
	char szSize[8];
	char szLanguage[4];
	HANDLE hFile;
	DWORD dwMode;
	int nFirst;
	int nSecond;
	int nThird;
	int nFourth;

	MainMenusFlushInput();
	dwMode = 0;
	if (!CpuIsSlow())
		strcpy(szSize, "640x292");
	else
	{
		dwMode = 2;
		strcpy(szSize, "640x146");
	}
	StrGetLanguageName(szLanguage, 0);
	sprintf(szPath, "%s\\video\\%s\\D2x_Intro_%s.bik", "DATA\\LOCAL", szLanguage, szSize);
	if (SFileOpenFileEx(NULL, szPath, 0, &hFile))
		SFileCloseFile(hFile);
	else
		sprintf(szPath, "%s\\video\\%s\\D2x_Intro%s.bik", "DATA\\LOCAL", "ENG", szSize);
	D2GfxWindowPlayCutscene(szPath, dwMode, 0);
	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
		sscanf(szValue, "%d.%d.%d.%d", &nFirst, &nSecond, &nThird, &nFourth);
	nFourth |= 128;
	sprintf(szValue, "%d.%d.%d.%d", 216, 148, 246, nFourth);
	SRegSaveString("Diablo II", "Aux Battle.net", 0, szValue);
}

static void __fastcall MainMenusTitle(void)
{
	void *ptText;

	MainMenusClear();
	MainMenusCreateChild(2);
	MainMenusCreateChild(3);
	MainMenusCreateChild(6);
	MainMenusCreateChild(7);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	ptText = MainMenusCreateChild(4);
	if (FogIsExpansion())
		D2WinTextBoxAddColorLineUnicode(ptText, StrGetStringByIndex(21882), 4, 0, 0);
	else
		D2WinTextBoxAddColorLineUnicode(ptText, StrGetStringByIndex(5104), 4, 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptText, StrGetStringByIndex(5105), 4, 0, 0);
	D2WinShowCursor(FALSE);
	MainMenusStartMusic();
}


static BOOL __fastcall MainMenusFileExists(DWORD dwUnused, const char *pszPath)
{
	HANDLE hFile;

	if (!SFileOpenFileEx(NULL, pszPath, 0, &hFile))
		return FALSE;
	SFileCloseFile(hFile);
	return TRUE;
}


static void __fastcall MainMenusFilmPath(char *pszPath, const char *pszFormat, const char *pszSize)
{
	char szLanguage[4];

	StrGetLanguageName(szLanguage, 0);
	sprintf(pszPath, pszFormat, "DATA\\LOCAL", szLanguage, pszSize);
	if (MainMenusFileExists(0, pszPath))
		return;
	if (StrGetUseLanguage())
	{
		sprintf(pszPath, pszFormat, "DATA\\LOCAL", "ENG", pszSize);
		if (MainMenusFileExists(0, pszPath))
			return;
	}
	else
	{
		sprintf(pszPath, pszFormat, "DATA\\LOCAL", "CHI", pszSize);
		if (MainMenusFileExists(0, pszPath))
			return;
	}
}

static void __fastcall MainMenusPlayIntro(void)
{
	char szPath[260];
	char szSize[8];
	DWORD dwMode;

	MainMenusFlushInput();
	dwMode = 0;
	if (!CpuIsSlow())
		strcpy(szSize, "640x292");
	else
	{
		dwMode = 2;
		strcpy(szSize, "640x146");
	}
	MainMenusFilmPath(szPath, "%s\\video\\%s\\d2intro%s.bik", szSize);
	D2GfxWindowPlayCutscene(szPath, dwMode, 0);
	MainMenusTitle();
}

BOOL __stdcall MainMenusOnSinglePlayer(_PARAMS *ptMsg)
{
	char szPattern[1024];
	char szSave[1024];
	HANDLE hFind;

	geMode = LAUNCHMODE_SINGLE;
	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	{
		WIN32_FIND_DATAA tFind;

		hFind = FindFirstFileA(szPattern, &tFind);
	}
	if (hFind != INVALID_HANDLE_VALUE)
	{
		FindClose(hFind);
		D2SoundFastFadeAll();
		MainMenusClear();
		CharSelOpen();
		return TRUE;
	}
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnOpenBattleNet(_PARAMS *ptMsg)
{
	geMode = LAUNCHMODE_OPENBATTLENET;
	MainMenusOpenLogin();
	return TRUE;
}

BOOL __fastcall MainMenusAnySave(void)
{
	char szPattern[1024];
	char szSave[1024];
	WIN32_FIND_DATAA tFind;
	HANDLE hFind;

	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	hFind = FindFirstFileA(szPattern, &tFind);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		FindClose(hFind);
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall MainMenusOnToCharSel(_PARAMS *ptMsg)
{
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnOtherMultiplayer(_PARAMS *ptMsg)
{
	MainMenusBackground();
	MainMenusCreateChild(255);
	MainMenusCreateChild(256);
	MainMenusCreateChild(257);
	return TRUE;
}

void __fastcall MainMenusCreditsEnd(void)
{
	int i;

	for (i = 50; i != 0; i--)
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
	D2WinTextBoxAddLineUTF(sgptCreditsCentre, "The End");
	sgnCreditsEnd = D2WinTextBoxGetTop(sgptCreditsCentre);
}

static Unicode * __fastcall MainMenusCreditsRead(int *pnCount)
{
	char szPath[260];
	char szLanguage[4];
	HANDLE hFile;
	char *ptFile;
	Unicode *pwszText;
	int nSize;
	int i;

	StrGetLanguageName(szLanguage, 0);
	char szName[12] = "Credits.txt";
	char szExpansionName[21] = "ExpansionCredits.txt";
	if (!FogIsExpansion())
		SStrPrintf(szPath, sizeof(szPath), "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, szName);
	else
		SStrPrintf(szPath, sizeof(szPath), "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, szExpansionName);
	if (!SafesockOpenStormFile(szPath, &hFile))
		return NULL;
	nSize = (int)SafesockGetStormFileSize(hFile, 0);
#line 4957
	ptFile = (char *)D2ALLOC2(nSize);
	D2ASSERT(ptFile);
	pwszText = NULL;
	memset(ptFile, 0, nSize);
	SafesockReadStormFile(hFile, ptFile, nSize, 0, 0, 0, 0);
	SafesockCloseStormFile(hFile);
	if (nSize <= 2)
		*pnCount = 0;
	else if (*(WORD *)ptFile == 65279)
	{
		*pnCount = (nSize - 2) / 2;
#line 5002
		pwszText = (Unicode *)D2ALLOC2(*pnCount * 2);
		memcpy(pwszText, ptFile + 2, *pnCount * 2);
	}
	else if (*(WORD *)ptFile == 65534)
	{
		*pnCount = (nSize - 2) / 2;
#line 5009
		pwszText = (Unicode *)D2ALLOC2(*pnCount * 2);
		memcpy(pwszText, ptFile + 2, *pnCount * 2);
		MainMenusSwapText(pwszText, *pnCount);
	}
	else
	{
		*pnCount = nSize;
#line 5018
		pwszText = (Unicode *)D2ALLOC2(nSize * 2 + 1);
		Unicode::win2Unicode(pwszText, ptFile, nSize);
	}
#line 5022
	D2FREE2(ptFile);
	for (i = 0; i < *pnCount; i++)
	{
		if (pwszText[i].wUnit == '\n' || pwszText[i].wUnit == '\r')
			pwszText[i] = 0;
	}
	return pwszText;
}

void __fastcall MainMenusCreditsPad(void)
{
	int nCentre;
	int nLeft;
	int nRight;

	nCentre = D2WinTextBoxGetTop(sgptCreditsCentre);
	nLeft = D2WinTextBoxGetTop(sgptCreditsLeft);
	nRight = D2WinTextBoxGetTop(sgptCreditsRight);
	while (nLeft > nRight)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
		nRight = D2WinTextBoxGetTop(sgptCreditsRight);
	}
	while (nLeft < nRight)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
		nLeft = D2WinTextBoxGetTop(sgptCreditsLeft);
	}
	while (nCentre > nLeft)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
		nLeft = D2WinTextBoxGetTop(sgptCreditsLeft);
		D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
	}
	while (nCentre < nLeft)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
		nCentre = D2WinTextBoxGetTop(sgptCreditsCentre);
	}
	D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
	D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
	D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
}

static __inline Unicode *MainMenusCreditsLine(Unicode *pwszLine, const Unicode *pwszText)
{
	return Unicode::strcpy(pwszLine, pwszText);
}

BOOL __fastcall MainMenusCreditsGapSides(void)
{
	D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
	return D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
}

BOOL __fastcall MainMenusCreditsGapCentre(void)
{
	return D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
}

BOOL __fastcall MainMenusCreditsLoad(DWORD dwUnused)
{
	Unicode *pwszFile;
	Unicode *pwszText;
	int nCount;
	int nLength;
	int i;

	nCount = 0;
	pwszFile = MainMenusCreditsRead(&nCount);
	pwszText = pwszFile;
	Unicode wszLine[1024];
#line 5101
	D2ASSERTMSG(pwszFile, "Credits.txt not found");
	for (i = 50; i != 0; i--)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
		D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
		D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
	}
	if (nCount != 0)
	{
		do
		{
			if (pwszText->wUnit == '*')
			{
				D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
				D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
				pwszText++;
				if (MainMenusCreditsLine(wszLine, pwszText))
					D2WinTextBoxAddColorLineUnicode(sgptCreditsCentre, wszLine, 1, 0, 0);
				else
					nCount = 0;
				nLength = Unicode::strlen(wszLine) + 2;
				nCount -= nLength;
				pwszText += nLength;
			}
			else
			{
				while (1)
				{
					if (nCount == 0)
						break;
					Unicode wszLeft[256];
					Unicode wszRight[256];
					wszLeft[0] = 0;
					wszRight[0] = 0;
					if (pwszText->wUnit < 128 && isalpha((char)pwszText->wUnit))
					{
						if (MainMenusCreditsLine(wszLine, pwszText))
						{
							Unicode::strcpy(wszLeft, wszLine);
							nLength = Unicode::strlen(wszLine) + 2;
							nCount -= nLength;
							pwszText += nLength;
						}
						else
							nCount = 0;
						if (nCount != 0 && pwszText->wUnit != '*')
						{
							if (MainMenusCreditsLine(wszLine, pwszText))
							{
								Unicode::strcpy(wszRight, wszLine);
								nLength = Unicode::strlen(wszLine) + 2;
								nCount -= nLength;
								pwszText += nLength;
							}
							else
								nCount = 0;
						}
					}
					else
						nCount = 0;
					if (wszLeft[0].wUnit && wszRight[0].wUnit)
					{
						D2WinTextBoxAddLineUnicode(sgptCreditsLeft, wszLeft);
						D2WinTextBoxAddLineUnicode(sgptCreditsRight, wszRight);
					}
					else
						D2WinTextBoxAddLineUnicode(sgptCreditsCentre, wszLeft);
					D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
					if (pwszText->wUnit == '*')
						break;
				}
			}
			MainMenusCreditsPad();
		} while (nCount != 0);
	}
	for (i = 50; i != 0; i--)
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
	D2WinTextBoxAddLineUTF(sgptCreditsCentre, "The End");
	sgnCreditsEnd = D2WinTextBoxGetTop(sgptCreditsCentre);
#line 5185
	D2FREE2(pwszFile);
	return TRUE;
}


void __fastcall MainMenusSwapText(Unicode *pwszText, DWORD dwCount)
{
	DWORD i;
	WORD wHigh;
	WORD wLow;

	for (i = 0; i < dwCount; i++)
	{
		wHigh = pwszText[i] >> 8;
		wLow = pwszText[i] << 8;
		pwszText[i] = wHigh ^ wLow;
	}
}

BOOL __stdcall MainMenusOnCredits(_PARAMS *ptMsg)
{
	MainMenusClear();
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusCreateChild(41);
	MainMenusCreateChild(42);
	if (!FogIsExpansion())
	{
		sgptCreditsLeft = MainMenusCreateChild(43);
		sgptCreditsRight = MainMenusCreateChild(44);
		sgptCreditsCentre = MainMenusCreateChild(45);
	}
	else
	{
		sgptCreditsLeft = MainMenusCreateChild(47);
		sgptCreditsRight = MainMenusCreateChild(48);
		sgptCreditsCentre = MainMenusCreateChild(49);
	}
	sgptCreditsTimer = MainMenusCreateChild(46);
	D2WinTimerDisableKey(sgptCreditsTimer);
	D2WinTimerSetPeriodic(sgptCreditsTimer);
	MainMenusCreditsLoad(0);
	D2WinTextBoxSetTop(sgptCreditsCentre, 20);
	D2WinTextBoxSetTop(sgptCreditsLeft, 20);
	D2WinTextBoxSetTop(sgptCreditsRight, 20);
	return TRUE;
}

BOOL __stdcall MainMenusOnCreditsTimer(_PARAMS *ptMsg)
{
	int nLine;

	nLine = D2WinTextBoxGetTop(sgptCreditsCentre);
	if (sgnCreditsEnd <= nLine + 10)
		MainMenusOpen();
	return TRUE;
}

BOOL __cdecl MainMenusAskPlayDisc(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(222);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(60);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(217);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5169), 0, 0, 0);
	sgfDiscCancel = FALSE;
	sgfDiscOk = FALSE;
	sgpfnDiscOpen = (DWORD)D2WinArchiveOpenPlayDisc;
	sgfDiscCinematics = FALSE;
	D2WinLoop(MainMenusDiscLoop);
	MainMenusDestroyBoxChildren();
	return sgfDiscOk;
}

BOOL __cdecl MainMenusAskExpansionDisc(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(222);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(60);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(217);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(21880), 0, 0, 0);
	sgfDiscCancel = FALSE;
	sgfDiscOk = FALSE;
	sgpfnDiscOpen = (DWORD)D2WinArchiveOpenPlayDisc;
	sgfDiscCinematics = FALSE;
	D2WinLoop(MainMenusDiscLoop);
	MainMenusDestroyBoxChildren();
	return sgfDiscOk;
}


static void __fastcall MainMenusCinematicsExpansion(BYTE bProgress)
{
	void *ptTitle;
	void *ptAct2;
	void *ptAct3;
	void *ptAct4;
	void *ptEnd;
	void *ptExpansionIntro;
	void *ptExpansionEnd;

	MainMenusClear();
	MainMenusDestroyBoxChildren();
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusCreateChild(8);
	MainMenusCreateChild(61);
	ptTitle = MainMenusCreateChild(62);
	D2WinTextBoxAddLineUnicode(ptTitle, StrGetStringByIndex(5114));
	MainMenusCreateChild(63);
	ptAct2 = MainMenusCreateChild(64);
	ptAct3 = MainMenusCreateChild(65);
	ptAct4 = MainMenusCreateChild(66);
	ptEnd = MainMenusCreateChild(67);
	ptExpansionIntro = MainMenusCreateChild(68);
	ptExpansionEnd = MainMenusCreateChild(69);
	MainMenusCreateChild(70);
	Unicode awszEmpty[1];
	switch (bProgress)
	{
	default:
		D2WinChildSetEnabled(ptAct2, FALSE);
		D2WinButtonSetTextUnicode(ptAct2, 10, awszEmpty, 0);
	case 2:
		D2WinChildSetEnabled(ptAct3, FALSE);
		D2WinButtonSetTextUnicode(ptAct3, 10, awszEmpty, 0);
	case 3:
		D2WinChildSetEnabled(ptAct4, FALSE);
		D2WinButtonSetTextUnicode(ptAct4, 10, awszEmpty, 0);
	case 4:
		D2WinChildSetEnabled(ptEnd, FALSE);
		D2WinButtonSetTextUnicode(ptEnd, 10, awszEmpty, 0);
	case 5:
		D2WinChildSetEnabled(ptExpansionIntro, FALSE);
		D2WinButtonSetTextUnicode(ptExpansionIntro, 10, awszEmpty, 0);
	case 6:
		D2WinChildSetEnabled(ptExpansionEnd, FALSE);
		D2WinButtonSetTextUnicode(ptExpansionEnd, 10, awszEmpty, 0);
	case 7:
		break;
	}
}


static BYTE __fastcall MainMenusDecodeProgress(const char *pszValue)
{
	int nFirst;
	int nSecond;
	int nThird;
	int nFourth;

	nFourth = 34;
	sscanf(pszValue, "%d.%d.%d.%d", &nFirst, &nSecond, &nThird, &nFourth);
	if ((BYTE)nFourth & 1)
		return 7;
	else if ((BYTE)nFourth & 128)
		return 6;
	else if ((BYTE)nFourth & 16)
		return 5;
	else if ((BYTE)nFourth & 8)
		return 4;
	else if ((BYTE)nFourth & 64)
		return 3;
	else
		return ((BYTE)nFourth & 4) ? 2 : 1;
}

BOOL __stdcall MainMenusOnCinematics(_PARAMS *ptMsg)
{
	char szValue[100];
	void *ptTitle;
	void *ptAct2;
	void *ptAct3;
	void *ptAct4;
	void *ptEnd;
	BYTE bProgress;

	D2SoundSmpFadeOutMaster(180);
	D2SoundSmpMusicStop();
	D2SoundSmpSetMasterVolume(255);
	MainMenusBackground();
	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
	{
		bProgress = MainMenusDecodeProgress(szValue);
	}
	else
	{
		bProgress = 1;
		sprintf(szValue, "%d.%d.%d.%d", 216, 148, 246, 34);
		SRegSaveString("Diablo II", "Aux Battle.net", 0, szValue);
	}
	if (FogIsExpansion())
	{
		MainMenusCinematicsExpansion(bProgress);
		return TRUE;
	}
	MainMenusCreateChild(50);
	ptTitle = MainMenusCreateChild(51);
	D2WinTextBoxAddLineUnicode(ptTitle, StrGetStringByIndex(5114));
	MainMenusCreateChild(52);
	ptAct2 = MainMenusCreateChild(53);
	ptAct3 = MainMenusCreateChild(54);
	ptAct4 = MainMenusCreateChild(55);
	ptEnd = MainMenusCreateChild(56);
	switch (bProgress)
	{
	default:
		D2WinChildSetEnabled(ptAct2, FALSE);
	case 2:
		D2WinChildSetEnabled(ptAct3, FALSE);
	case 3:
		D2WinChildSetEnabled(ptAct4, FALSE);
	case 4:
		D2WinChildSetEnabled(ptEnd, FALSE);
	case 5:
	case 6:
	case 7:
		break;
	}
	MainMenusCreateChild(57);
	return TRUE;
}

void __fastcall MainMenusFlushInput(void)
{
	MSG tMsg;

	while (PeekMessageA(&tMsg, NULL, 0, 0, PM_REMOVE))
		switch (tMsg.message)
		{
		case WM_QUIT:
		case WM_CHAR:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_RBUTTONDOWN:
		case WM_RBUTTONUP:
		case WM_MBUTTONDOWN:
		case WM_MBUTTONUP:
			break;
		default:
			TranslateMessage(&tMsg);
			DispatchMessageA(&tMsg);
			break;
		}
}

static void __fastcall MainMenusPlayFilm(_PARAMS *ptMsg, const char *pszFormat)
{
	MainMenusClear();
	MainMenusDestroyBoxChildren();
	MainMenusFlushInput();
	if (D2WinCutsceneCreateWindow())
	{
		char szPath[260];
		char szSize[8];
		DWORD dwMode;

		dwMode = 0;
		if (!CpuIsSlow())
			strcpy(szSize, "640x292");
		else
		{
			dwMode = 2;
			strcpy(szSize, "640x146");
		}
		MainMenusFilmPath(szPath, pszFormat, szSize);
		D2GfxWindowPlayCutscene(szPath, dwMode, 0);
		D2WinCutsceneCloseWindow(TRUE);
	}
	MainMenusFlushInput();
	MainMenusOnCinematics(ptMsg);
}

BOOL __stdcall MainMenusOnFilmIntro(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenCinematicsDisc(MainMenusAskCinematicsDisc, FALSE, FALSE))
	{
		D2WinArchiveCloseDiscs();
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
		return FALSE;
	}
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\d2intro%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmActTwoStart(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenCinematicsDisc(MainMenusAskCinematicsDisc, FALSE, FALSE))
	{
		D2WinArchiveCloseDiscs();
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
		return FALSE;
	}
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act02start%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmActThreeStart(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenCinematicsDisc(MainMenusAskCinematicsDisc, FALSE, FALSE))
	{
		D2WinArchiveCloseDiscs();
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
		return FALSE;
	}
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act03start%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmActFourStart(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenCinematicsDisc(MainMenusAskCinematicsDisc, FALSE, FALSE))
	{
		D2WinArchiveCloseDiscs();
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
		return FALSE;
	}
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act04start%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmEnd(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenCinematicsDisc(MainMenusAskCinematicsDisc, FALSE, FALSE))
	{
		D2WinArchiveCloseDiscs();
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
		return FALSE;
	}
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act04end%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmExpansionIntro(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams))
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\D2x_Intro_%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmExpansionEnd(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams))
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\D2x_Out_%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnCinematicsCancel(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, MainMenusAskExpansionDisc, FALSE, gptParams);
	MainMenusStartMusic();
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnPlayDiscOk(_PARAMS *ptMsg)
{
	sgfDiscOk = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusOnCinematicsDiscOk(_PARAMS *ptMsg)
{
	sgfDiscOk = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusOnDiscCancel(_PARAMS *ptMsg)
{
	MainMenusOnCinematics(ptMsg);
	sgfDiscCancel = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusDiscLoop(DWORD dwPass)
{
	if (sgfDiscCancel || sgfDiscOk)
		D2WinQuitLoop();
	return TRUE;
}

void __fastcall MainMenusCinematicsDiscBox(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(214);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(58);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(59);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(217);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5170), 0, 0, 0);
}

void __fastcall MainMenusPlayDiscBox(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(222);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(60);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(217);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5169), 0, 0, 0);
}

BOOL __cdecl MainMenusAskCinematicsDisc(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(214);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(58);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(59);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(217);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5170), 0, 0, 0);
	sgfDiscCancel = FALSE;
	sgfDiscOk = FALSE;
	sgpfnCinematicsDiscOpen = (DWORD)D2WinArchiveOpenCinematicsDisc;
	sgfDiscCinematics = TRUE;
	D2WinLoop(MainMenusDiscLoop);
	MainMenusDestroyBoxChildren();
	return sgfDiscOk;
}

BOOL __stdcall MainMenusOnTcpIp(_PARAMS *ptMsg)
{
	geMode = LAUNCHMODE_TCPIP;
	MainMenusOpenTcpIp();
	return TRUE;
}

BOOL __stdcall MainMenusOnBattleNet(_PARAMS *ptMsg)
{
	geMode = LAUNCHMODE_BATTLENET;
	MainMenusOpenLogin();
	return TRUE;
}

BOOL __stdcall MainMenusOnGateway(_PARAMS *ptMsg)
{
	BNGatewayAccess *ptGateways;
	int nCurrent;
	int nLine;
	int nTop;
	int nLines;
	int i;

	MainMenusBackground();
	MainMenusCreateChild(71);
	D2WinTextBoxAddLineUnicode(MainMenusCreateChild(72), StrGetStringByIndex(11055));
	D2WinTextBoxAddLineUnicode(MainMenusCreateChild(73), StrGetStringByIndex(11056));
	sgptGatewayList = MainMenusCreateChild(74);
	MainMenusCreateChild(75);
	MainMenusCreateChild(76);
	ptGateways = gptComInt->pfnGetGateways();
	nCurrent = ptGateways->nCurrent;
	for (i = 1; i <= ptGateways->nCount; i++)
		D2WinTextBoxAddLineUTF(sgptGatewayList, ptGateways->Name(i));
	nTop = D2WinTextBoxGetTop(sgptGatewayList);
	nLines = D2WinTextBoxGetVisibleLines(sgptGatewayList);
	nLine = nCurrent - 1;
	if (nLine < nTop || nLine - nTop > nLines)
	{
		D2WinTextBoxSetTop(sgptGatewayList, nLine);
		nLine = 0;
	}
	D2WinTextBoxSetSelectedNum(sgptGatewayList, nLine);
	MainMenusShowGateway();
	return TRUE;
}

BOOL __fastcall MainMenusIsDoubleClick(_PARAMS *ptMsg)
{
	POINT tCursor;
	DWORD dwNow;
	BOOL fDouble;

	fDouble = TRUE;
	if (ptMsg->dwMessage != WM_LBUTTONDOWN)
		fDouble = FALSE;
	dwNow = GetTickCount();
	if ((int)(dwNow - sgdwLastClick) > 300)
		fDouble = FALSE;
	GetCursorPos(&tCursor);
	if (abs(tCursor.y - sgtLastClick.y) + abs(tCursor.x - sgtLastClick.x) > 4)
		fDouble = FALSE;
	sgdwLastClick = dwNow;
	sgtLastClick.x = tCursor.x;
	sgtLastClick.y = tCursor.y;
	return fDouble;
}

void __fastcall MainMenusRestart(void)
{
	MainMenusClear();
	MainMenusOpen();
}

void __fastcall MainMenusPickGateway(void)
{
	BNGatewayAccess *ptGateways;
	int nLine;

	ptGateways = gptComInt->pfnGetGateways();
	nLine = D2WinTextBoxGetSelectedNum(sgptGatewayList);
	if (nLine != -1)
	{
		nLine++;
		ptGateways->SetCurGateway(nLine);
		SRegSaveString("Diablo II", "Preferred Realm", 0, ptGateways->Realm(nLine));
	}
}

BOOL __stdcall MainMenusOnGatewayList(_PARAMS *ptMsg)
{
	if (MainMenusIsDoubleClick(ptMsg))
	{
		MainMenusPickGateway();
		MainMenusRestart();
	}
	return TRUE;
}

BOOL __stdcall MainMenusOnGatewayOk(_PARAMS *ptMsg)
{
	MainMenusPickGateway();
	MainMenusRestart();
	return TRUE;
}

BOOL __stdcall MainMenusOnGatewayCancel(_PARAMS *ptMsg)
{
	MainMenusClear();
	MainMenusStartMusic();
	MainMenusOpen();
	return TRUE;
}

static void __fastcall MainMenusShowGateway(void)
{
	char szName[256];
	BNGatewayAccess *ptGateways;
	int nCurrent;
	int i;


	ptGateways = gptComInt->pfnGetGateways();
	nCurrent = ptGateways->nCurrent;
	SStrCopy(szName, ptGateways->Name(nCurrent), 256);
	Unicode wszName[256];
	Unicode::toUnicode(wszName, szName, 256);
	Unicode wszFormat[256];
	Unicode::strcpy(wszFormat, StrGetStringByIndex(11049));
	Unicode wszText[256];
	memset(wszText, 0, 256);
	Unicode::sprintf(256, wszText, wszFormat, wszName);
	for (i = 0; i < Unicode::strlen(wszText); i++)
		wszText[i] = wszText[i].toUpper();
	D2WinButtonSetTextUnicode(sgptGatewayButton, 10, wszText, 0);
}

BOOL __stdcall MainMenusOnExit(_PARAMS *ptMsg)
{
	sgnResult = 0;
	D2SoundSmpFadeOutMaster(180);
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnHostGame(_PARAMS *ptMsg)
{
	gptParams->dwGameType = 8;
	strcpy(gptParams->szServerIp, SafesockGetLocalAddress());
	geMode = LAUNCHMODE_TCPIP;
	gptParams->dwGameFlags = 4;
	if (!MainMenusAnySave())
	{
		MainMenusOpenClassSelect();
		return TRUE;
	}
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

void __fastcall MainMenusJoinAnswer(const BYTE *pbMessage, int nSize)
{
	if (nSize == -1)
		return;
	switch (pbMessage[0])
	{
	case 174:
		sgfJoined = TRUE;
		break;
	case 175:
		sgfJoined = FALSE;
		break;
	}
}

BOOL __stdcall MainMenusJoinLoop(DWORD dwPass)
{
	BYTE abMessage[512];

	if (D2NetGetCltSysMsg(abMessage, sizeof(abMessage)) != -1)
	{
		switch (abMessage[0])
		{
		case 174:
			sgfJoined = TRUE;
			D2WinQuitLoop();
			return TRUE;
		case 175:
			sgfJoined = FALSE;
			break;

		}
	}
	if (sgfJoined || MainMenusWaitCancelled())
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusLoopOnce(DWORD dwPass)
{
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnJoinGame(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	D2WinDestroyChild(&sgptTcpIpTimer);
	ptChild = MainMenusCreateBoxChild(271);
	D2WinSetInputChild(ptChild, FALSE);
	MainMenusCreateBoxChild(270);
	ptChild = MainMenusCreateBoxChild(268);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11039));
	sgptJoinEdit = MainMenusCreateBoxChild(269);
	if (!sgszJoinAddress[0])
		SRegLoadString("Diablo II", "LastTcpIp", 0, sgszJoinAddress, sizeof(sgszJoinAddress));
	D2WinEditBoxSetStringUTF(sgptJoinEdit, sgszJoinAddress);
	D2WinSetKeyFocus(sgptJoinEdit);
	D2WinEditBoxSelectAll(sgptJoinEdit);
	ptChild = MainMenusCreateBoxChild(272);
	D2WinSetEscapeButton(ptChild);
	MainMenusCreateBoxChild(273);
	return TRUE;
}

BOOL __stdcall MainMenusOnJoinCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	sgptTcpIpTimer = MainMenusCreateChild(267);
	D2WinTimerDisableKey(sgptTcpIpTimer);
	D2WinTimerSetPeriodic(sgptTcpIpTimer);
	return TRUE;
}

BOOL __stdcall MainMenusConnectLoop(DWORD dwPass)
{
	DWORD dwState;

	dwState = D2NetClientPollConnect();
	if (dwState == 0)
	{
		sgfConnected = FALSE;
		D2WinQuitLoop();
		return TRUE;
	}
	if (dwState == 2)
	{
		sgfConnected = TRUE;
		D2WinQuitLoop();
	}
	return TRUE;
}

static BOOL __fastcall MainMenusJoinAddress(char *pszAddress)
{
	const Unicode *pwszAddress;
	const char *pszResolved;
	int nPart1, nPart2, nPart3, nPart4;

	pwszAddress = D2WinEditBoxGetString(sgptJoinEdit);
	Unicode::toUtf(pszAddress, pwszAddress, 256);
	if (!pszAddress[0])
		return FALSE;

	strncpy(sgszJoinAddress, pszAddress, 255);
	sgszJoinAddress[255] = 0;
	SRegSaveString("Diablo II", "LastTcpIp", 0, sgszJoinAddress);
	if (sscanf(pszAddress, "%d.%d.%d.%d", &nPart1, &nPart2, &nPart3, &nPart4) != 4)
	{
		pszResolved = SafesockResolve(pszAddress);
		if (pszResolved)
			strcpy(pszAddress, pszResolved);
		else
		{
			D2WinEditBoxSetStringUTF(sgptJoinEdit, "");
			return FALSE;
		}
	}
	return TRUE;
}



static BOOL __fastcall MainMenusJoinConnect(const char *pszAddress)
{
	sgfConnected = FALSE;
	D2NetClientInit(0, pszAddress);
	D2WinLoop(MainMenusConnectLoop);
	return sgfConnected;
}

BOOL __stdcall MainMenusOnJoinOk(_PARAMS *ptMsg)
{
	char szAddress[1024];
	const Unicode *pwszText;

	if (!MainMenusJoinAddress(szAddress))
		return TRUE;
	strcpy(gptParams->szServerIp, szAddress);
	MainMenusWaitBox();
	D2WinLoop(MainMenusLoopOnce);
	if (!MainMenusJoinConnect(szAddress))
	{
		D2NetClientClose();
		MainMenusDestroyBoxChildren();
		pwszText = StrGetStringByIndex(5211);
		MainMenusCancelBox(pwszText, MainMenusOpenTcpIp, TRUE);
		return TRUE;
	}
	MainMenusWaitBox();
	D2WinLoop(MainMenusJoinLoop);
	D2NetClientClose();
	MainMenusDestroyBoxChildren();
	if (sgfWaitCancelled)
		return TRUE;
	geMode = LAUNCHMODE_TCPIP;
	gptParams->dwGameType = 9;
	gptParams->wJoinId = 1;
	MainMenusToCharSel();
	return TRUE;
}

BOOL __stdcall MainMenusOnCreateOnRealm(_PARAMS *ptMsg)
{
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __fastcall MainMenusEnterRealm(const char *pszName, const char *pszRealm)
{
	int nState;

	if (!D2MCPIsConnected())
	{
		nState = MainMenusConnectRealm(pszRealm, FALSE);
		if (nState > 0 && nState <= 2)
		{
			D2MCPClose();
			return FALSE;
		}
	}
	MainMenusWaitBox();
	ToMCPSendDeleteCharacter(pszName, 0);
	D2WinLoop(MainMenusMcpLoopDeleteCharacter);
	return TRUE;
}


BOOL __fastcall MainMenusUpgradeCharacter(const char *pszName, const char *pszRealm)
{
	int nState;

	if (!D2MCPIsConnected())
	{
		nState = MainMenusConnectRealm(pszRealm, FALSE);
		if (nState > 0 && nState <= 2)
		{
			D2MCPClose();
			return FALSE;
		}
	}
	MainMenusWaitBox();
	ToMCPSendUpgradeCharacter(pszName);
	D2WinLoop(MainMenusMcpLoopUpgradeCharacter);
	return D2MCPGetStatus() == 0;
}

static void __fastcall MainMenusErrorBox(int nString, PFNLAUNCHPENDING pfnAfter);


static void __fastcall MainMenusOkBoxSmallFont(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	DWORD dwFont;

	dwFont = sgatControls[224].field_28;
	sgatControls[224].field_28 = (DWORD)&sgatFontDesc[3];
	MainMenusOkBox(pwszText, pfnAfter);
	sgatControls[224].field_28 = dwFont;
}

BOOL __fastcall MainMenusStart(const char *pszName, WORD wFlags, BYTE bClass, const char *pszRealm)
{
	BOOL fRealm;
	DWORD dwStatus;

	fRealm = (BOOL)(pszRealm[0] != '\0');
	strcpy((char *)gptParams->szName, (const char *)pszName);
	strcpy((char *)gptParams->szCharRealm, (const char *)pszRealm);
	gptParams->wCharFlags = (WORD)wFlags;
	MainMenusSetClass(bClass);
	if (geMode == LAUNCHMODE_BATTLENET || geMode == LAUNCHMODE_OPENBATTLENET)
	{
		if (gptComInt->pfnIsConnected() == FALSE)
		{
			MainMenusBackground();
			if (BNetConnect() == FALSE)
				return FALSE;
			if (!BNetLogin(gptParams, FALSE, FALSE))
				return FALSE;
		}
	}
	if (geMode == LAUNCHMODE_SINGLE)
	{
		gptParams->bConnectMode = 1;
		sgnResult = 1;
		gptParams->dwGameType = 0;
		gptParams->dwGameFlags = 4;
		if ((wFlags & 4) != 0)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_TCPIP)
	{
		gptParams->bConnectMode = 3;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if ((wFlags & 4) != 0)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		D2WinQuitLoop();
		return TRUE;
	}
	if (fRealm != FALSE)
	{
		switch (MainMenusConnectRealm(pszRealm, FALSE))
		{
		case 1:
			return FALSE;
		case 2:
			MainMenusFailBox(StrGetStringByIndex(5211), MainMenusToCharSel);
			return TRUE;
		}
		if (D2MCPGetStatus())
		{
			D2MCPClose();
			switch (D2MCPGetStatus())
			{
			case 2:
				MainMenusFailBox(StrGetStringByIndex(5211), MainMenusToCharSel);
				break;
			case 71:
				MainMenusFailBox(StrGetStringByIndex(5212), MainMenusToCharSel);
				break;
			default:
				MainMenusFailBox(StrGetStringByIndex(5211), MainMenusToCharSel);
				break;
			}
			return TRUE;
		}
		ToMCPSelectCharacter((const char *)gptParams->szName);
		MainMenusWaitBox();
		D2WinLoop(MainMenusMcpLoopSelectCharacter);
		dwStatus = D2MCPGetStatus();
		if (dwStatus == 70 || D2MCPIsConnected() == FALSE)
		{
			MainMenusDestroyBoxChildren();
			MainMenusFailBox(StrGetStringByIndex(5133), MainMenusToCharSel);
			return FALSE;
		}
		if (dwStatus == 123)
		{
			ErrorManagerLog("Character '%s' expired", gptParams->szName);
			Unicode awszText[256];
			Unicode awszName[256];
			Unicode::win2Unicode(awszName, gptParams->szName, 256);
			D2MCPClose();
			Unicode::sprintf(256, awszText, StrGetStringByIndex(10075), awszName);
			MainMenusDestroyBoxChildren();
			MainMenusOkBoxSmallFont(awszText, MainMenusToCharSel);
			return FALSE;
		}

		if (MainMenusWaitCancelled() != FALSE)
		{
			MainMenusDestroyBoxChildren();
			return FALSE;
		}
	}
	else
	{
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
	}
	if (fRealm != FALSE)
		gptParams->bConnectMode = 2;
	else
	{
		gptParams->bConnectMode = 4;
		gptParams->dwGameFlags = 4;
		if ((wFlags & 4) != 0)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
	}
	sgnResult = 3;
	MainMenusWaitBox();
	D2WinLoop(MainMenusLoopOnce);
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewCharacter(_PARAMS *ptMsg)
{
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnIntro(_PARAMS *ptMsg)
{
	if (D2WinCutsceneCreateWindow())
		MainMenusPlayIntro();
	D2WinCutsceneCloseWindow(TRUE);
	MainMenusTitle();
	return TRUE;
}

BOOL __stdcall MainMenusOnTitleEnd(_PARAMS *ptMsg)
{
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnCharSelExit(_PARAMS *ptMsg)
{
	BNetLeave();
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnBackToMain(_PARAMS *ptMsg)
{
	MainMenusOpen();
	return TRUE;
}


BOOL __stdcall MainMenusToCharSelSecond(_PARAMS *ptMsg)
{
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

static BOOL __fastcall MainMenusSaveExists(void)
{
	char szSave[1024];
	char szUtf[256];
	char szPath[260];
	char szName[256];
	HANDLE hFile;
	const Unicode *pwszEdit;

	SafesockGetSavePath(szSave, 1024);
	pwszEdit = D2WinEditBoxGetString(sgptNameEdit);
	Unicode::toUtf(szUtf, pwszEdit, 256);
	sprintf(szName, "%s", szUtf);
	sprintf(szPath, "%s%s.d2s", szSave, szName);
	hFile = SafesockCreateFile(szPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (hFile != INVALID_HANDLE_VALUE)
	{
		SafesockCloseHandle(hFile);
		return TRUE;
	}
	return FALSE;
}

void __fastcall MainMenusSetClass(BYTE bClass)
{
	gptParams->bClass = bClass;
	gptParams->bAmazon = 0;
	gptParams->bBarbarian = 0;
	gptParams->bNecromancer = 0;
	gptParams->bPaladin = 0;
	gptParams->bSorceress = 0;
	gptParams->field_085[0] = 0;
	gptParams->field_085[1] = 0;
	if (bClass == LAUNCHCLASS_AMAZON)
		gptParams->bAmazon = 1;
	else if (bClass == LAUNCHCLASS_BARBARIAN)
		gptParams->bBarbarian = 1;
	else if (bClass == LAUNCHCLASS_NECROMANCER)
		gptParams->bNecromancer = 1;
	else if (bClass == LAUNCHCLASS_PALADIN)
		gptParams->bPaladin = 1;
	else if (bClass == LAUNCHCLASS_SORCERESS)
		gptParams->bSorceress = 1;
	else if (bClass == LAUNCHCLASS_DRUID)
		gptParams->field_085[0] = 1;
	else if (bClass == LAUNCHCLASS_ASSASSIN)
		gptParams->field_085[1] = 1;
}

static void __fastcall MainMenusNewChar(void)
{
	char szName[256];
	const Unicode *pwszEdit;

	if (MainMenusSaveExists() == TRUE && geMode != LAUNCHMODE_BATTLENET)
	{
		MainMenusMessageBox(StrGetStringByIndex(5165), MainMenusDestroyBoxChildren);
		return;
	}

	if (gptParams->bClass == 6 || gptParams->bClass == 5)
		gptParams->wCharFlags |= 32;
	pwszEdit = D2WinEditBoxGetString(sgptNameEdit);
	Unicode::toUtf(szName, pwszEdit, 256);
	sprintf(gptParams->szName, "%s", szName);
	gptParams->szCharRealm[0] = 0;

	if ((gptParams->wCharFlags & 32) != 0)
		sgfNewExpansionChar = TRUE;
	if (gptParams->wCharFlags & 4)
	{
		MainMenusOpenHardcore();
		return;
	}
	if (geMode == LAUNCHMODE_SINGLE)
	{
		MainMenusClear();
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName);
		gptParams->bConnectMode = 1;
		gptParams->dwGameType = 0;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		D2WinQuitLoop();
		return;
	}
	else if (geMode == LAUNCHMODE_TCPIP)
	{
		MainMenusClear();
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName);
		gptParams->bConnectMode = 3;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		D2WinQuitLoop();
		return;
	}
	else if (geMode == LAUNCHMODE_OPENBATTLENET)
	{
		MainMenusClear();
		D2MCPClose();
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName);

		gptParams->bCharLevel = 1;
		SMemCopy(gptParams->abCharGfx, NEWCHAR_GFX, sizeof(gptParams->abCharGfx));
		SMemZero(gptParams->abCharColors, sizeof(gptParams->abCharColors));
		gptParams->bCharLadder = (gptParams->wCharFlags & 64) != 0;
		gptParams->wCharSaveFlags = gptParams->wCharFlags;
		gptParams->bConnectMode = 4;
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
		sgnResult = 3;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		if ((gptParams->wCharFlags & 32) != 0)
			gptParams->dwGameFlags |= 1048576;
		D2WinQuitLoop();
		return;
	}
	else if (geMode == LAUNCHMODE_BATTLENET)
		MainMenusCreateOnRealm();
}

BOOL __stdcall MainMenusOnCreateLocal(_PARAMS *ptMsg)
{
	char szFile[260];
	char szName[32];
	HANDLE hFile;

	{
		char szPath[1024];

		SafesockGetSavePath(szPath, sizeof(szPath));
		strcpy(szName, gptParams->szName);
		sprintf(szFile, "%s%s.d2s", szPath, szName);
	}
	hFile = SafesockCreateFile(szFile, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (hFile != INVALID_HANDLE_VALUE)
	{
		SafesockCloseHandle(hFile);
		MainMenusCancelBox(StrGetStringByIndex(5165), CharSelOpen, FALSE);
		return TRUE;
	}
	D2MCPClose();
	SaveLoadSetExtraFlag(FALSE);
	SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
	SaveLoadWrite(gptParams->szName);
	gptParams->bConnectMode = 2;
	sgnResult = 3;
	D2WinQuitLoop();
	return TRUE;
}



void __fastcall MainMenusCreateOnRealm(void)
{
	char szName[80];

	switch (MainMenusConnectRealm(CharSelGetRealm(), FALSE))
	{
	case 1:
	case 2:
		MainMenusOpenClassSelect();
		return;
	}
	if (D2MCPGetStatus() || !D2MCPIsConnected())
	{
		D2MCPClose();
		switch (D2MCPGetStatus())
		{
		case 2:
			MainMenusFailBox(StrGetStringByIndex(5211), MainMenusToCharSel);
			break;
		case 71:
			MainMenusFailBox(StrGetStringByIndex(5212), MainMenusToCharSel);
			break;
		case 10:
		case 11:
		case 12:
			MainMenusFailBox(StrGetStringByIndex(5213), MainMenusOpenClassSelect);
			break;
		default:
			MainMenusFailBox(StrGetStringByIndex(5212), MainMenusToCharSel);
			break;
		}
		return;
	}
	ErrorManagerLog("Authorized by Shard");
	if (D2MCPIsConnected())
	{
		ErrorManagerLog("Send Create Character to Shard");
		gptParams->bCharLevel = 1;
		SMemCopy(gptParams->abCharGfx, NEWCHAR_GFX, sizeof(gptParams->abCharGfx));
		SMemZero(gptParams->abCharColors, sizeof(gptParams->abCharColors));
		gptParams->bCharLadder = (gptParams->wCharFlags >> 6) & 1;
		gptParams->wCharSaveFlags = gptParams->wCharFlags;
		ToMCPCreateCharacter(gptParams->szName, gptParams->bClass, gptParams->wCharFlags);
		MainMenusWaitBox();
		D2WinLoop(MainMenusMcpLoopCreateCharacter);
		if (MainMenusWaitCancelled())
		{
			MainMenusDestroyBoxChildren();
			return;
		}
		switch (D2MCPGetStatus())
		{
		case 0:
			ErrorManagerLog("Created Character '%s'", gptParams->szName);
			SaveLoadSetExtraFlag(TRUE);
			SStrCopy(gptParams->szCharRealm, CharSelGetRealm(), 2147483647);
			gptParams->wCharFlags |= 2;
			gptParams->bConnectMode = 2;
			sgnResult = 3;
			break;
		case 20:
			{
			ErrorManagerLog("Character '%s' already exists in Realm", gptParams->szName);
			D2MCPClose();
			Unicode awszText[256];
			Unicode awszName[256];
			Unicode::win2Unicode(awszName, gptParams->szName, 256);
			Unicode::sprintf(256, awszText, StrGetStringByIndex(11059), awszName);
			MainMenusNoticeBox(awszText, MainMenusOpenClassSelect);
			return;
			}
		default:

			Unicode awszName[100];
			ErrorManagerLog("Error from MCP trying to create '%s' (err=%d)", gptParams->szName, D2MCPGetStatus());
			D2MCPClose();
			Unicode awszText[255];
			Unicode::strcpy(awszText, StrGetStringByIndex(5214));
			Unicode awszText2[255];
			Unicode::strcpy(awszText2, StrGetStringByIndex(5215));
			sprintf(szName, "%s", gptParams->szName);
			Unicode::toUnicode(awszName, szName, 100);
			Unicode::strcat(awszText, awszName);
			Unicode::strcat(awszText, awszText2);
			MainMenusOkBox(awszText, MainMenusOpenClassSelect);
			return;
		}
	}
	D2WinQuitLoop();
}


static __inline void __fastcall MainMenusKeepAccount(void *hAccount, void *hPassword)
{
	const Unicode *pwszText;
	DWORD dwHash;
	DWORD dwLength;

	if (hAccount)
	{
		pwszText = D2WinEditBoxGetString(hAccount);
		Unicode::unicode2Win(BNET_ACCOUNT(gptParams), pwszText, 256);
	}
	if (hPassword)
	{
		pwszText = D2WinEditBoxGetString(hPassword);
		Unicode::unicode2Win(BNET_PASSWORD(gptParams), pwszText, 256);
		dwHash = SStrHashPath(BNET_PASSWORD(gptParams));
		gptParams->dwPasswordHash = dwHash;
		dwLength = SStrLen(BNET_PASSWORD(gptParams));
		gptParams->dwPasswordLength = dwLength;
	}
}

BOOL __stdcall MainMenusOnBoxButton(_PARAMS *ptMsg)
{
	if (gpfnPending)
		gpfnPending();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewAccount(_PARAMS *ptMsg)
{
	char szRoot[1024];
	DWORD dwTotal;
	DWORD dwFree;
	DWORD dwBytes;
	DWORD dwSectors;
	DWORD i;

	MainMenusKeepAccount(sgptLoginAccount, sgptLoginPassword);
	SafesockGetSavePath(szRoot, sizeof(szRoot));
	for (i = 0; i < sizeof(szRoot); i++)
	{
		if (szRoot[i] == '\\')
		{
			szRoot[i + 1] = 0;
			break;
		}
	}
	dwSectors = 0;
	dwBytes = 0;
	dwFree = 0;
	dwTotal = 0;
	GetDiskFreeSpaceA(szRoot, &dwSectors, &dwBytes, &dwFree, &dwTotal);
	if (!(dwFree * dwBytes * dwSectors >= 5000)) {
		MainMenusOkBox(StrGetStringByIndex(5149), MainMenusToCharSel);
		return TRUE; }
	return MainMenusOpenTerms();
}


void __fastcall MainMenusOpenChangePassword(void)
{
	void *ptChild;

	MainMenusBackground();
	MainMenusCreateChild(21);
	MainMenusCreateChild(22);
	MainMenusCreateChild(24);
	MainMenusCreateChild(25);
	ptChild = MainMenusCreateChild(26);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5224));
	ptChild = MainMenusCreateChild(27);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11052));
	ptChild = MainMenusCreateChild(29);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11053));
	ptChild = MainMenusCreateChild(30);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(11054));
	if (FogIsExpansion())
		ptChild = MainMenusCreateChild(33);
	else
		ptChild = MainMenusCreateChild(31);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11051), 0, 0, 0);
	sgptLoginAccount = MainMenusCreateChild(89);
	D2WinEditBoxSetKeyProc(sgptLoginAccount, MainMenusNewAccountFilter);
	D2WinEditBoxSetMaxLength(sgptLoginAccount, 16);
	D2WinEditBoxSetStringUTF(sgptLoginAccount, BNET_ACCOUNT(gptParams));
	sgptLoginPassword = MainMenusCreateChild(90);
	D2WinEditBoxSetKeyProc(sgptLoginPassword, MainMenusPasswordFilter);
	D2WinEditBoxSetMaxLength(sgptLoginPassword, 13);
	sgptLoginNewPassword = MainMenusCreateChild(91);
	D2WinEditBoxSetMaxLength(sgptLoginNewPassword, 13);
	sgptLoginPasswordAgain = MainMenusCreateChild(92);
	D2WinEditBoxSetMaxLength(sgptLoginPasswordAgain, 13);
	if (*BNET_ACCOUNT(gptParams))
		D2WinSetKeyFocus(sgptLoginPassword);
	else
		D2WinSetKeyFocus(sgptLoginAccount);
	D2WinEditBoxSetTabNext(sgptLoginAccount, sgptLoginPassword);
	D2WinEditBoxSetTabNext(sgptLoginPassword, sgptLoginNewPassword);
	D2WinEditBoxSetTabNext(sgptLoginNewPassword, sgptLoginPasswordAgain);
	D2WinEditBoxSetTabNext(sgptLoginPasswordAgain, sgptLoginAccount);
	MainMenusCreateChild(93);
	MainMenusCreateChild(94);
}



static void __fastcall MainMenusErrorBox(int nString, PFNLAUNCHPENDING pfnAfter)
{
	MainMenusOkBox(StrGetStringByIndex(nString), pfnAfter);
}

BOOL __stdcall MainMenusOnNothing(_PARAMS *ptMsg)
{
	return TRUE;
}




static BOOL __stdcall MainMenusOnAccountSettings(_PARAMS *ptMsg)
{
	const Unicode *pwszAccount;

	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	Unicode::unicode2Win(BNET_ACCOUNT(gptParams), pwszAccount, 256);
	BNetOpenAccountSettings();
	return TRUE;
}

BOOL __stdcall MainMenusOnReturn(_PARAMS *ptMsg)
{
	MainMenusOpenChangePassword();
	return TRUE;
}

BOOL __stdcall MainMenusOnLogin(_PARAMS *ptMsg)
{
	char szPattern[1024];
	char szPath[1024];
	HANDLE hFind;

	if (!ptMsg)
	{
		MainMenusOpen();
		return TRUE;
	}
	if (!D2WinChildGetEnabled(sgptLoginOk))
		return FALSE;
	MainMenusKeepAccount(sgptLoginAccount, sgptLoginPassword);
	if (!BNetLogin(gptParams, FALSE, FALSE))
		return TRUE;
	SRegSaveString("Diablo II", "Last BNet", 0, BNET_ACCOUNT(gptParams));

	if (geMode == LAUNCHMODE_BATTLENET)
	{
		D2SoundFastFadeAll();
		MainMenusClear();
		CharSelOpen();
	}
	else
	{
		SafesockGetSavePath(szPath, sizeof(szPath));
		sprintf(szPattern, "%s*.d2s", szPath);
		{ WIN32_FIND_DATAA tFind;
		hFind = FindFirstFileA(szPattern, &tFind); }
		if (hFind != INVALID_HANDLE_VALUE)
		{
			FindClose(hFind);
			D2SoundFastFadeAll();
			MainMenusClear();
			CharSelOpen();
		}
		else
			MainMenusOpenClassSelect();
	}
	return TRUE;
}

BOOL __stdcall MainMenusOnLoginExit(_PARAMS *ptMsg)
{
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewAccountOk(_PARAMS *ptMsg)
{
	const Unicode *pwszAccount;
	const Unicode *pwszPassword;
	const Unicode *pwszAgain;
	const Unicode *pwszText;
	int nLength;

	if (!ptMsg)
	{
		MainMenusOpenLogin();
		return TRUE;
	}
	MainMenusKeepAccount(sgptLoginAccount, sgptLoginPassword);
	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	pwszAgain = D2WinEditBoxGetString(sgptLoginPasswordAgain);
	nLength = Unicode::strlen(pwszAccount);
	if (nLength < 2)
	{
		pwszText = StrGetStringByIndex(5216);
		MainMenusCancelBox(pwszText, MainMenusOpenNewAccount, TRUE);
		return TRUE;
	}
	if (nLength > 15){ MainMenusErrorBox(5217, MainMenusOpenNewAccount); return TRUE; }
	if (Unicode::stricmp(pwszPassword, pwszAgain)){ MainMenusErrorBox(5218, MainMenusOpenNewAccount); return TRUE; }
	nLength = Unicode::strlen(pwszPassword);
	if (nLength < 2){ MainMenusErrorBox(5219, MainMenusOpenNewAccount); return TRUE; }
	if (nLength > 20){ MainMenusErrorBox(5220, MainMenusOpenNewAccount); return TRUE; }
	MainMenusAccountConfirm();
	return TRUE;

}

BOOL __stdcall MainMenusOnChangePassword(_PARAMS *ptMsg)
{
	const Unicode *pwszAccount;
	const Unicode *pwszPassword;
	const Unicode *pwszNewPassword;
	const Unicode *pwszAgain;
	const Unicode *pwszText;
	int nLength;

	if (!ptMsg)
	{
		BNetOpenAccountSettings();
		return TRUE;
	}
	MainMenusKeepAccount(sgptLoginAccount, sgptLoginNewPassword);
	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	pwszNewPassword = D2WinEditBoxGetString(sgptLoginNewPassword);
	pwszAgain = D2WinEditBoxGetString(sgptLoginPasswordAgain);
	Unicode::unicode2Win(gszNewPassword, pwszPassword, 256);
	nLength = Unicode::strlen(pwszAccount);
	if (nLength < 2)
	{
		pwszText = StrGetStringByIndex(5216);
		MainMenusCancelBox(pwszText, MainMenusOpenChangePassword, TRUE);
		return TRUE;
	}
	if (nLength > 15)
	{
		pwszText = StrGetStringByIndex(5217);
		MainMenusCancelBox(pwszText, MainMenusOpenChangePassword, TRUE);
		return TRUE;
	}
	if (Unicode::stricmp(pwszNewPassword, pwszAgain)){ MainMenusErrorBox(5218, MainMenusOpenChangePassword); return TRUE; }
	nLength = Unicode::strlen(pwszNewPassword);
	if (nLength < 2){ MainMenusErrorBox(5219, MainMenusOpenChangePassword); return TRUE; }
	if (nLength > 20){ MainMenusErrorBox(5220, MainMenusOpenChangePassword); return TRUE; }
	gfConnectBoxCancelled = FALSE;
	if (!BNetLogin(gptParams, FALSE, TRUE))
	{
		if (gfConnectBoxCancelled)
			MainMenusOpenChangePassword();
		return TRUE;
	}
	SRegSaveString("Diablo II", "Last BNet", 0, BNET_ACCOUNT(gptParams));
	MainMenusDestroyBoxChildren();
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnToLoginScreen(_PARAMS *ptMsg)
{
	MainMenusOpenLogin();
	return TRUE;
}

int __fastcall MainMenusRealmState(void)
{
	DWORD dwResult;

	if (sgfRealmFailed)
		return 1;
	if (!D2MCPGetThread())
		return 2;
	dwResult = WaitForSingleObject(D2MCPGetThread(), 0);

	switch (dwResult)
	{
	case WAIT_OBJECT_0:
		return 0;
	case WAIT_TIMEOUT:
		return 3;
	case WAIT_FAILED:
		return 2;
	}
	return 2;
}



int __fastcall MainMenusConnectRealm(const char *pszRealm, BOOL fAsync)
{
	D2COMINTREPLY *ptReply;
	int nState;

	if (*pszRealm && gptParams->szRealm[0] && !strcmp(pszRealm, gptParams->szRealm) && D2MCPIsConnected())
		return 0;
	if (!fAsync)
		MainMenusWaitBox();
	D2MCPClose();
	sgfRealmFailed = FALSE;
	if (!*pszRealm)
	{
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
		if (!fAsync)
			MainMenusDestroyBoxChildren();
		return 0;
	}
	ptReply = NULL;
	if (gptComInt != NULL)
		ptReply = gptComInt->pfnRequestRealmLogon(pszRealm, "password");
	if (ptReply == NULL)
	{
		if (!fAsync)
			MainMenusDestroyBoxChildren();
		return 2;
	}
	if (ptReply->dwLength == 8)
	{
		if (!fAsync)
			MainMenusDestroyBoxChildren();
		return 2;
	}
	SStrCopy(gptParams->szRealm, pszRealm, 256);
	SStrCopy(gptParams->szCharRealm, pszRealm, 256);
	D2MCPConnect(&ptReply->tConnect);

	nState = 3;
	if (!fAsync)
	{
		D2WinLoop(MainMenusRealmLoop);
		nState = MainMenusRealmState();
		MainMenusDestroyBoxChildren();
	}
	return nState;
}


BOOL __stdcall MainMenusRealmLoop(DWORD dwPass)
{
	if (MainMenusWaitCancelled())
	{
		sgfRealmFailed = TRUE;
		D2WinQuitLoop();
		return TRUE;
	}
	if (MainMenusRealmState() != 3)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnAccountCreate(_PARAMS *ptMsg)
{
	char szPattern[1024];
	char szSave[1024];
	HANDLE hFind;

	gfConnectBoxCancelled = FALSE;
	if (!BNetLogin(gptParams, TRUE, FALSE))
	{
		if (gfConnectBoxCancelled)
			MainMenusOpenLogin();
		return TRUE;
	}
	SRegSaveString("Diablo II", "Last BNet", 0, BNET_ACCOUNT(gptParams));

	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	{
		WIN32_FIND_DATAA tFind;

		hFind = FindFirstFileA(szPattern, &tFind);
	}
	if (hFind != INVALID_HANDLE_VALUE)
	{
		FindClose(hFind);
		D2SoundFastFadeAll();
		MainMenusClear();
		CharSelOpen();
		return TRUE;
	}
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnAccountCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	MainMenusOpenLogin();
	return TRUE;
}

static void __fastcall MainMenusAccountConfirm(void)
{
	D2WINCONTROL *ptChild;
	DWORD eFont;
	int nHeight;
	int nSpacing;

	MainMenusSkyStill();
	MainMenusCreateBoxChild(77);
	MainMenusCreateBoxChild(99);
	MainMenusCreateBoxChild(100);
	ptChild = MainMenusCreateBoxChild(95);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5227), 0, 0, 0);
	ptChild = MainMenusCreateBoxChild(96);
	eFont = D2WinFontSet(5);
	nHeight = D2WinFontGetHeight();
	D2WinFontSet(eFont);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5228), 0, 0, 0);
	nSpacing = -nHeight / 10;
	D2WinTextBoxSetLineSpacing(ptChild, nSpacing, 0);
	ptChild = MainMenusCreateBoxChild(97);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5229), 0, 0, 0);
	D2WinTextBoxSetLineSpacing(ptChild, nSpacing, 0);
	ptChild = MainMenusCreateBoxChild(98);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(11127), 0, 0, 0);
}

/* FIT (name and place ours): chosen because its import, D2Win's D2CompSetEmblem, gives 1.10's import order; nothing calls it, the linker drops it, and 1.10 has no witness for it.
   The text is 1.09d's, which has these lines twice in CharSel.cpp (from its lines 1086 and 1414); 1.10 took the guild emblem out there and
   uses the byte of its picture for the ladder mark, so the field is called bLadder now. */
void __fastcall MainMenusShowFigure(D2CHARSELENTRY *ptNode)
{
	D2ASSERT(ptNode->hUnit);
	if (ptNode->bLadder)
		D2CompSetEmblem(ptNode->hUnit, ptNode->bLadder, ptNode->bEmblemColor1, ptNode->bEmblemColor2);
	D2CompSetDirection(ptNode->hUnit, 0);
	D2CompSetFrame(ptNode->hUnit, 0);
	D2CompSetMode(ptNode->hUnit, 5);
}

void __fastcall MainMenusLoadClassCels(void)
{
	char szPath[260];

	if (sghCel1002ddec)
		return;
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\MediumSelButtonBlank", "DATA\\GLOBAL");
	sghCel1002de00 = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\charactercreationscreenEXP", "DATA\\GLOBAL");
	else
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\CharacterCreate", "DATA\\GLOBAL");
	sghCel1002ddec = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\fire", "DATA\\GLOBAL");
	sghCel1002ddf0 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\textbox", "DATA\\GLOBAL");
	sghCel1002de54 = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\clickbox", "DATA\\GLOBAL");
	sghCel1002de58 = D2WinArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
	{
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\joingameclickboxgrey", "DATA\\GLOBAL");
		sghCelExpansionBox = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\assassin\\asnu1", "DATA\\GLOBAL");
		sgahCelAssassin[0] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\assassin\\asnu2", "DATA\\GLOBAL");
		sgahCelAssassin[1] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\assassin\\asfw", "DATA\\GLOBAL");
		sgahCelAssassin[2] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\assassin\\asnu3", "DATA\\GLOBAL");
		sgahCelAssassin[3] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\assassin\\asbw", "DATA\\GLOBAL");
		sgahCelAssassin[4] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\druid\\dznu1", "DATA\\GLOBAL");
		sgahCelDruid[0] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\druid\\dznu2", "DATA\\GLOBAL");
		sgahCelDruid[1] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\druid\\dzfw", "DATA\\GLOBAL");
		sgahCelDruid[2] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\druid\\dznu3", "DATA\\GLOBAL");
		sgahCelDruid[3] = D2WinArchiveLoadCel(szPath, 0);
		wsprintfA(szPath, "%s\\ui\\FrontEnd\\druid\\dzbw", "DATA\\GLOBAL");
		sgahCelDruid[4] = D2WinArchiveLoadCel(szPath, 0);
	}
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amnu1", "DATA\\GLOBAL");
	sgahCel1002de74[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amnu2", "DATA\\GLOBAL");
	sgahCel1002de74[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amfw", "DATA\\GLOBAL");
	sgahCel1002de74[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amnu3", "DATA\\GLOBAL");
	sgahCel1002de74[3] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\ambw", "DATA\\GLOBAL");
	sgahCel1002de74[4] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu1", "DATA\\GLOBAL");
	sgahCel1002de88[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu2", "DATA\\GLOBAL");
	sgahCel1002de88[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nefw", "DATA\\GLOBAL");
	sgahCel1002de88[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu3", "DATA\\GLOBAL");
	sgahCel1002de88[3] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nebw", "DATA\\GLOBAL");
	sgahCel1002de88[4] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\banu1", "DATA\\GLOBAL");
	sgahCel1002de9c[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\banu2", "DATA\\GLOBAL");
	sgahCel1002de9c[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\bafw", "DATA\\GLOBAL");
	sgahCel1002de9c[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\banu3", "DATA\\GLOBAL");
	sgahCel1002de9c[3] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\babw", "DATA\\GLOBAL");
	sgahCel1002de9c[4] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu1", "DATA\\GLOBAL");
	sgahCel1002deb0[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu2", "DATA\\GLOBAL");
	sgahCel1002deb0[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sofw", "DATA\\GLOBAL");
	sgahCel1002deb0[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu3", "DATA\\GLOBAL");
	sgahCel1002deb0[3] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sobw", "DATA\\GLOBAL");
	sgahCel1002deb0[4] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\panu1", "DATA\\GLOBAL");
	sgahCel1002dec4[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\panu2", "DATA\\GLOBAL");
	sgahCel1002dec4[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\pafw", "DATA\\GLOBAL");
	sgahCel1002dec4[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\panu3", "DATA\\GLOBAL");
	sgahCel1002dec4[3] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\pabw", "DATA\\GLOBAL");
	sgahCel1002dec4[4] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sofws", "DATA\\GLOBAL");
	sgahCel1002df08[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu3s", "DATA\\GLOBAL");
	sgahCel1002df08[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sobws", "DATA\\GLOBAL");
	sgahCel1002df08[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nefws", "DATA\\GLOBAL");
	sgahCel1002def4[0] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu3s", "DATA\\GLOBAL");
	sgahCel1002def4[1] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nebws", "DATA\\GLOBAL");
	sgahCel1002def4[2] = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\bafws", "DATA\\GLOBAL");
	sghCel1002df1c = D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\pafws", "DATA\\GLOBAL");
	sghCel1002df30 = D2WinArchiveLoadCel(szPath, 0);
}

BOOL __stdcall MainMenusOnDifficultyCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	return TRUE;
}


void __fastcall MainMenusTextBox(const Unicode *pwszText, PFNLAUNCHPENDING pfnAfter, BOOL fOk)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;

	MainMenusDestroyBoxChildren();
	ptBox = MainMenusCreateBoxChild(222);
	D2WinSetInputChild(ptBox, TRUE);
	ptButton = MainMenusCreateBoxChild(fOk != FALSE ? 225 : 223);
	ptText = MainMenusCreateBoxChild(224);
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusSetBoxText(ptText, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}


void __fastcall MainMenusAdjustLayout(void)
{
	if (StrGetUseLanguage() == 9)
	{
		sgatControls[81].nY = 155;
		sgatControls[26].nY = 334;
		sgatControls[27].nY = 388;
		sgatControls[28].nY = 442;
		sgatControls[31].nY = 240;
		sgatControls[32].nY = 344;
		sgatControls[95].nY = 156;
		sgatControls[201].nY = 506;
		sgatControls[202].nY = 555;
		sgatControls[189].nY = 575;
		sgatControls[211].nY = 555;
		sgatControls[191].nY = 555;
		sgatControls[193].nY = 575;
		sgatControls[195].nY = 595;
		sgatControls[259].nY = 70;
		sgatControls[268].nY = 238;
	}
}
