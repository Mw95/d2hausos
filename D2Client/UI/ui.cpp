/* The statement logic of UIDrawProgressStates, UIAppendColorCode and UITestDialogOpen follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\ui.cpp"

#include "D2Client.h"
#define VK_OEM_3 192
#define WM_MOUSEWHEEL 522
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"
#include "D2Lang.h"
#include "D2CMP.h"
#include "D2Common.imports.h"
#include "UNIT/UnitRead.h"
#define UI_TOGGLE		2
#define UI_STATE_SHARE	0

struct UIKEYREC
{
 	int			anIndex[8];
 	CLIENTMSGHANDLER	*ptTable;
};

#pragma pack(push, 1)
struct UIQUESTPIC
{
 	int			nLevel;
 	int			nQuest;
 	char		szName[5];
};
#pragma pack(pop)

static int sgnUiTextX = -1;
static int sgnUiTextY = -1;
static BOOL sgfUi10143438;
static DWORD sgdwUiUnused1014343c_b5;   /* STAND-IN: dead data + searched name */
static DIALOG *sgpUiAskDialog;
static SpinnerWrapper *sgpUiAskSpin;
static EditBoxWrapper *sgpUiNumberBoxEditBox;
static ButtonWrapper *sgpUiAskButtonOk;
static ButtonWrapper *sgpUiAskCancelBtn;
static BOOL sgfUiNumberActive;
static Unicode sgawszUiHover[80];
static int sgnUiHoverPosX;
static int sgnUiHoverPosY;
static DWORD sgdwUiHoverShade;
static Unicode sgawszUiTitle[256];
static DWORD sgdwUiTitleColor;
static HCELFILE sghUiBoxCel;
static HCELFILE sghUiActTitlePic;
static Unicode sgawszUiMonName[256];
static DWORD sgdwUiMonNameColor = 0;
static Unicode sgwszUiMonMods[256];
typedef int T_sganUiState[NUM_UI];
static struct UISTATEBLOCK
{
	int anUiState[NUM_UI];
	DWORD dwUiTick;
	int nUi101436cc;
} sgtUiStateBlock = { 0 };
#define sganUiState (sgtUiStateBlock.anUiState)
#define sgdwUiTick (sgtUiStateBlock.dwUiTick)
#define sgnUi101436cc (sgtUiStateBlock.nUi101436cc)
int gnUiPanelX = 0;
int gnUiPanelY = 0;
static DWORD sgdwUiUnused101436dc = 0;
static BOOL sgfUi101436e0 = 0;
static BOOL sgfUiLoading = 0;
static DWORD sgadwUiUnused101436e8[3] = { 0 };
static HCELFILE sghUiPentspin = { 0 };
static HCELFILE sghUiBuySell = { 0 };
static HCELFILE sghUiFocus16 = { 0 };
static DWORD sgdwUi10143708 = 0;
static HCELFILE sghLoadScreenProgress = { 0 };
static DWORD sgdwUi10143710 = 0;
static BOOL sgfUi10143714 = 0;
static int sgnUiActLevel = 0;
static int sgnUiActPicTime = 0;
static HCELFILE sghUiDiedHardcore = { 0 };
static HCELFILE sghUiDiedInst = { 0 };
static BOOL sgfUiDrawProgress = 0;
static int sgnUiProgressStep = 0;
static int sganUiStatePool[3][NUM_UI] = { 0 };
static DWORD sgdwUi10143838 = 0;
static int sgnUi1014383c = 0;
static BYTE sgabUiLoadColor[2] = { 0 };
static DWORD sgdwUi10143844 = 0;

void __stdcall UIOnExpireMessagesKey(_PARAMS *ptMsg);

static const CLIENTMSGHANDLER sgatUiHandlers1010b9f8[4] =
{
	{ 0, WM_LBUTTONDOWN, UIPanelOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIPanelOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIPanelOnMouseMove },
	{ 0, WM_RBUTTONDOWN, UIPanelOnRButtonDown },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010ba28[4] =
{
	{ 0, WM_LBUTTONDOWN, UIInvOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvOnLButtonUp },
	{ 0, WM_RBUTTONDOWN, UIInvOnRButtonDown },
	{ 0, WM_MOUSEMOVE, UIInvOnMouseMove },
};

static CLIENTMSGHANDLER sgatUiHandlers1010ba58[8] =
{
	{ 0, WM_RBUTTONDOWN, UIInvNPCTradeOnRButtonDown },
	{ 0, WM_LBUTTONDOWN, UIInvNPCTradeOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvNPCTradeOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvNPCTradeOnMouseMove },
	{ 3, VK_ESCAPE, UIInvNPCTradeOnCloseKey },
	{ 3, VK_SPACE, UIInvNPCTradeOnCloseKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
	{ 3, 'W', UIInvOnWeaponSwapKey },
};

static const UIKEYREC sgtUiKeys6fba94b8 = { { 4, -1, 5, -1, -1, -1, 7, -1 }, sgatUiHandlers1010ba58 };

static const CLIENTMSGHANDLER sgatUiHandlers1010bae0[2] =
{
	{ 0, WM_LBUTTONDOWN, UISkillstreeOnMouseDown },
	{ 0, WM_LBUTTONUP, UISkillstreeOnMouseUp },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010baf8[1] =
{
	{ 0, WM_LBUTTONDOWN, UISpellselOnLButtonDown },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bb08[2] =
{
	{ 0, WM_LBUTTONDOWN, UICharOnLButtonDown },
	{ 0, WM_LBUTTONUP, UICharOnLButtonUp },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bb50[2] =
{
	{ 0, WM_LBUTTONDOWN, LevelUpOnStatsLButtonDown },
	{ 0, WM_LBUTTONUP, LevelUpOnStatsLButtonUp },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bb68[1] =
{
	{ 3, VK_F11, PartyOnKeySelectUnit },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bb78[2] =
{
	{ 0, WM_LBUTTONDOWN, LevelUpOnSkillsLButtonDown },
	{ 0, WM_LBUTTONUP, LevelUpOnSkillsLButtonUp },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bb90[7] =
{
	{ 0, WM_LBUTTONDOWN, UIRestartMenuOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIRestartMenuOnLButtonUp },
	{ 3, VK_DOWN, UIRestartMenuOnDownKey },
	{ 3, VK_UP, UIRestartMenuOnUpKey },
	{ 3, VK_LEFT, UIRestartMenuOnLeftKey },
	{ 3, VK_RIGHT, UIRestartMenuOnRightKey },
	{ 3, VK_RETURN, UIRestartMenuOnEnterKey },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bbe8[13] =
{
	{ 0, WM_LBUTTONDOWN, CmdOnMouseDown },
	{ 0, WM_LBUTTONUP, CmdOnMouseUp },
	{ 0, WM_RBUTTONDOWN, CmdOnMouseDown },
	{ 0, WM_RBUTTONUP, CmdOnMouseUp },
	{ 3, VK_DOWN, CmdOnArrowDown },
	{ 3, VK_UP, CmdOnArrowUp },
	{ 3, VK_LEFT, CmdOnArrowLeft },
	{ 3, VK_RIGHT, CmdOnArrowRight },
	{ 3, VK_RETURN, CmdOnEnter },
	{ 3, VK_DELETE, CmdOnClearBinding },
	{ 3, 8, CmdOnClearBinding },
	{ 3, VK_ESCAPE, CmdOnCancelKey },
	{ 3, VK_SPACE, CmdOnCancelKey },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bca0[1] =
{
	{ 0, WM_MOUSEWHEEL, CmdOnWheel },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bcb0[5] =
{
	{ 3, VK_UP, UIAutomapOnUpKey },
	{ 3, VK_DOWN, UIAutomapOnDownKey },
	{ 3, VK_RIGHT, UIAutomapOnRightKey },
	{ 3, VK_LEFT, UIAutomapOnLeftKey },
	{ 3, VK_END, UIAutomapOnEndKey },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bcf0[4] =
{
	{ 0, WM_RBUTTONDOWN, UIQuestLogOnOpenButtonDown },
	{ 0, WM_RBUTTONUP, UIQuestLogOnOpenButtonUp },
	{ 0, WM_LBUTTONDOWN, UIQuestLogOnOpenButtonDown },
	{ 0, WM_LBUTTONUP, UIQuestLogOnOpenButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bd20[7] =
{
	{ 0, WM_RBUTTONDOWN, UIQuestLogOnPanelButtonDown },
	{ 0, WM_RBUTTONUP, UIQuestLogOnPanelButtonUp },
	{ 0, WM_LBUTTONDOWN, UIQuestLogOnPanelButtonDown },
	{ 0, WM_LBUTTONUP, UIQuestLogOnPanelButtonUp },
	{ 3, VK_ESCAPE, UIQuestLogOnCloseKey },
	{ 3, VK_ESCAPE, UIQuestLogOnCloseKey },
	{ 3, VK_ESCAPE, UIQuestLogOnCloseKey },
};

static const UIKEYREC sgtUiKeys6fba96d8 = { { 5, -1, 6, -1, -1, -1, -1, -1 }, sgatUiHandlers1010bd20 };

static const CLIENTMSGHANDLER sgatUiHandlers1010bd78[2] =
{
	{ 0, WM_LBUTTONDOWN, UITextOnScrollButtonDown },
	{ 0, WM_RBUTTONDOWN, UITextOnScrollButtonDown },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010bd90[5] =
{
	{ 0, WM_LBUTTONDOWN, WpMouseDown },
	{ 0, WM_LBUTTONUP, WpMouseUp },
	{ 0, WM_RBUTTONDOWN, WpMouseDown },
	{ 0, WM_RBUTTONUP, WpMouseUp },
	{ 0, WM_CHAR, WpCancel },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010be00[2] =
{
	{ 0, WM_LBUTTONDOWN, UIRestartMiniOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIRestartMiniOnLButtonUp },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010be18[2] =
{
	{ 0, WM_LBUTTONDOWN, UIPartyOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIPartyOnLButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010be30[13] =
{
	{ 0, WM_RBUTTONDOWN, UIInvTradeOnRButton },
	{ 0, WM_RBUTTONUP, UIInvTradeOnRButton },
	{ 0, WM_LBUTTONDOWN, UIInvTradeOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvTradeOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvTradeOnMouseMove },
	{ 3, VK_ESCAPE, UIInvTradeOnCloseKey },
	{ 3, VK_SPACE, UIInvTradeOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
	{ 3, VK_SPACE, UIInvTradeOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, 'N', UIOnExpireMessagesKey },
	{ 3, 'W', UIInvOnWeaponSwapKey },
};

static const UIKEYREC sgtUiKeys6fba9788 = { { 5, 7, 6, 10, 11, -1, 12, -1 }, sgatUiHandlers1010be30 };

static CLIENTMSGHANDLER sgatUiHandlers1010bec0[8] =
{
	{ 0, WM_RBUTTONDOWN, UIInvNPCTradeOnRButtonDown },
	{ 0, WM_LBUTTONDOWN, UIInvBankOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvBankOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvBankOnMouseMove },
	{ 3, VK_ESCAPE, UIInvBankOnCloseKey },
	{ 3, VK_SPACE, UIInvBankOnCloseKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
	{ 3, 'W', UIInvOnWeaponSwapKey },
};

static const UIKEYREC sgtUiKeys6fba97b0 = { { 4, -1, 5, -1, -1, -1, 7, -1 }, sgatUiHandlers1010bec0 };

static CLIENTMSGHANDLER sgatUiHandlers1010bf48[7] =
{
	{ 0, WM_RBUTTONDOWN, UIInvNPCTradeOnRButtonDown },
	{ 0, WM_LBUTTONDOWN, UIInvCubeOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvCubeOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvCubeOnMouseMove },
	{ 3, VK_ESCAPE, UIInvCubeOnCloseKey },
	{ 3, VK_SPACE, UIInvCubeOnCloseKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
};

static const UIKEYREC sgtUiKeys6fba97d8 = { { 4, -1, 5, -1, -1, -1, -1, -1 }, sgatUiHandlers1010bf48 };

static CLIENTMSGHANDLER sgatUiHandlers1010c188[2] =
{
	{ 3, VK_SPACE, UIPanelOnKeyClose },
	{ 3, VK_SPACE, UIPanelOnKeyClose },
};

static const UIKEYREC sgtUiKeys6fba9918 = { { 0, -1, 1, -1, -1, -1, -1, -1 }, sgatUiHandlers1010c188 };

static const CLIENTMSGHANDLER sgatUiHandlers1010c1a0[5] =
{
	{ 0, WM_LBUTTONDOWN, HelpOnLButtonDown },
	{ 0, WM_LBUTTONUP, HelpOnLButtonUp },
	{ 3, VK_SPACE, HelpOnKeyClose },
	{ 3, VK_ESCAPE, HelpOnKeyClose },
	{ 0, WM_CHAR, HelpOnChar },
};

static const CLIENTMSGHANDLER sgatUiHandlers1010c1e0[2] =
{
	{ 0, WM_LBUTTONDOWN, HelpHintOnLButtonDown },
	{ 0, WM_LBUTTONUP, HelpHintOnLButtonUp },
};

static const CLIENTMSGHANDLER sgatUiHandlers6fba9998[3] =
{
	{ 0, WM_LBUTTONDOWN, PartyOnHirelingButtonUp },
	{ 0, WM_MOUSEMOVE, PartyOnHirelingMouseMove },
	{ 0, WM_RBUTTONDOWN, PartyOnHirelingButtonDown },
};

static const CLIENTMSGHANDLER sgatUiHandlers6fba99c0[3] =
{
	{ 0, WM_LBUTTONDOWN, UIInvHirelingOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvHirelingOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvHirelingOnMouseMove },
};

static const CLIENTMSGHANDLER sgatUiHandlers6fba99e8[2] =
{
	{ 0, WM_LBUTTONDOWN, UIInvRecipeScrollOnLButtonDown },
	{ 0, WM_MOUSEMOVE, UIInvRecipeScrollOnMouseMove },
};

static UIQUESTPIC sgatUiQuestPics[2] = { { 8, 1, "A1Q1" }, { 20, 5, "A1Q5" } };
static int sgnUiQuestPics = 2;
static int sgnUiProgressRight = 148;
static int sgnUiProgressBottom = 64;
static int sgnUiProgressBottomHigh = 64;

static int sgaanUiStates[NUM_UI][NUM_UI] =
{
	{ 0, 2, 0, 1, 1, 0, 0, 0, 1, 1, 0, 3, 3, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0 },
	{ 0, 0, 2, 1, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 1, 1 },
	{ 0, 1, 1, 2, 1, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1 },
	{ 0, 1, 0, 1, 2, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 1 },
	{ 0, 1, 2, 2, 2, 2, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 0, 1, 0, 1, 2, 0, 1, 0, 1, 1, 1, 1, 1, 1, 2, 1, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0 },
	{ 0, 2, 2, 2, 2, 0, 0, 0, 3, 2, 0, 2, 0, 2, 3, 2, 2, 0, 3, 0, 3, 3, 3, 3, 2, 3, 3, 3, 3, 3, 3, 0, 2, 2, 2, 0, 2, 2 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0 },
	{ 0, 2, 2, 2, 2, 2, 2, 2, 3, 2, 2, 2, 3, 2, 3, 3, 3, 0, 1, 0, 2, 3, 3, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 0, 2, 1 },
	{ 0, 0, 2, 2, 2, 0, 0, 0, 0, 2, 0, 0, 3, 0, 0, 2, 0, 0, 3, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 0, 2, 2, 2, 0, 2, 1 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 4, 2, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 2, 2, 3, 2, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 0, 2, 0 },
	{ 0, 0, 1, 1, 0, 1, 0, 0, 4, 1, 0, 1, 1, 0, 1, 3, 1, 2, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 1, 1 },
	{ 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 0, 0, 1, 0, 1, 1, 3, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0 },
	{ 0, 3, 3, 3, 3, 3, 0, 0, 4, 3, 3, 3, 3, 0, 3, 2, 0, 0, 3, 0, 2, 2, 2, 3, 2, 1, 1, 1, 1, 1, 1, 3, 2, 2, 2, 0, 3, 1 },
	{ 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 1, 3, 0, 3, 1, 1, 0, 1, 0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 1, 2, 2, 2, 2, 2, 1, 2, 2, 0, 1, 0, 1, 0, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 0, 2, 1 },
	{ 0, 1, 1, 1, 1, 2, 0, 0, 1, 1, 1, 1, 3, 0, 3, 1, 1, 0, 1, 0, 1, 1, 2, 3, 2, 3, 3, 3, 3, 3, 3, 1, 1, 1, 1, 0, 1, 1 },
	{ 0, 1, 1, 1, 1, 2, 0, 0, 1, 1, 1, 1, 3, 0, 3, 1, 1, 0, 1, 0, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1 },
	{ 0, 1, 1, 1, 1, 2, 0, 0, 1, 1, 1, 1, 3, 0, 3, 1, 1, 0, 1, 0, 1, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 },
	{ 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 3, 0, 3, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 1, 1 },
	{ 0, 2, 2, 2, 2, 0, 0, 0, 2, 2, 2, 2, 3, 0, 3, 2, 2, 0, 2, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 0, 3, 2, 2, 0, 2, 2 },
	{ 0, 1, 1, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1 },
	{ 0, 2, 2, 2, 2, 0, 0, 0, 3, 2, 2, 2, 3, 0, 3, 2, 1, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 0, 3, 2, 2, 0, 2, 1 },
	{ 0, 2, 2, 2, 2, 0, 0, 0, 3, 1, 2, 2, 3, 0, 3, 2, 1, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 0, 1, 2, 2, 0, 2, 1 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 3, 1, 2, 2, 3, 0, 3, 2, 2, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 1, 1, 2, 2, 0, 2, 1 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 3, 1, 2, 2, 3, 0, 3, 2, 2, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 0, 1, 2, 2, 0, 2, 1 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 3, 1, 2, 2, 3, 0, 3, 2, 2, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 0, 1, 2, 2, 0, 2, 1 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 3, 1, 2, 2, 3, 0, 3, 2, 2, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 1, 1, 2, 2, 0, 2, 1 },
	{ 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 0, 2, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 3, 3, 1, 0, 0, 0, 0, 0 },
	{ 0, 2, 2, 2, 2, 2, 0, 0, 3, 1, 2, 2, 3, 0, 3, 2, 2, 0, 1, 0, 2, 0, 2, 3, 2, 3, 3, 3, 3, 3, 3, 1, 1, 0, 0, 0, 2, 1 },
	{ 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 1, 2, 1, 2, 2, 2, 2, 2, 1, 0, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2, 1 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 2, 0, 0, 0 },
	{ 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 2, 1 },
	{ 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 1, 2 },
};
static int *sgapnStateTbl[NUM_UI] =
{
	sganUiStatePool[0],
	sgaanUiStates[0],
	sgaanUiStates[1],
	sgaanUiStates[2],
	sgaanUiStates[3],
	sgaanUiStates[4],
	sgaanUiStates[5],
	sgaanUiStates[6],
	sgaanUiStates[7],
	sgaanUiStates[18],
	sgaanUiStates[8],
	sgaanUiStates[9],
	sgaanUiStates[10],
	sgaanUiStates[11],
	sgaanUiStates[12],
	sgaanUiStates[13],
	sgaanUiStates[14],
	sgaanUiStates[15],
	sgaanUiStates[16],
	sganUiStatePool[1],
	sgaanUiStates[17],
	sgaanUiStates[22],
	sgaanUiStates[23],
	sgaanUiStates[24],
	sgaanUiStates[25],
	sgaanUiStates[26],
	sgaanUiStates[27],
	sgaanUiStates[28],
	sgaanUiStates[29],
	sgaanUiStates[30],
	sgaanUiStates[31],
	sgaanUiStates[32],
	sgaanUiStates[33],
	sgaanUiStates[34],
	sgaanUiStates[35],
	sganUiStatePool[2],
	sgaanUiStates[36],
	sgaanUiStates[37],
};
static int sgNumStateTbl = NUM_UI;
static BOOL sgfUiOpenDelay = TRUE;
static int sgnUi1010d758 = 19;

static void __fastcall UISetPanelKeys(const UIKEYREC *ptKeys);
BOOL __fastcall UIGetFreeScreenRect(RECT *ptRect);
static void __fastcall UISetMonsterImmunities(UNIT *ptUnit);
static __inline BOOL UISetHoverTextPos(UNIT *ptUnit);
static void __fastcall UIGetPlayerHoverName(UNIT *ptUnit, DWORD *pnPercent, DWORD *pdwColor, Unicode *pwszText, int nMax);
void __fastcall UIDrawTitleText(void);
void __fastcall UIDrawMonsterModsText(void);
static void __fastcall UIDrawCenteredText(const Unicode *pwszText, DWORD dwFont, int nY, DWORD dwColor);
static void __fastcall UIDrawDeathScreens(void);
static void __fastcall UIDestroyNumberBox(void);
static void __fastcall UIOnUnitHoverName(UNIT *ptUnit);
static BOOL __fastcall UINumberBoxOnDialog(void);
static BOOL __fastcall UINumberBoxOnEdit(void);
static BOOL __fastcall UINumberBoxOnSpin(void);
static BOOL __fastcall UINumberBoxOnAccept(void);
static BOOL __fastcall UINumberBoxOnCancel(void);

void __stdcall UIOnExpireMessagesKey(_PARAMS *ptMsg)
{
	UITextExpireGlobalMessages();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

HCELFILE __fastcall UILoadCel(const char *pszName)
{
	char szPath[MAX_PATH];
	char *pszEnd;
	int i;

	wsprintfA(szPath, "%s\\UI\\", "DATA\\GLOBAL");
	pszEnd = &szPath[SStrLen(szPath)];
	for (i = 0; pszName[i] != 0; i++)
		*pszEnd++ = pszName[i];
	*pszEnd = 0;
	return ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInit(void)
{
	char szPath[MAX_PATH];
	DWORD dwMiniPanel;
	int i;

	UIPanelInit();
	UIRestartInitMiniPanel();
	UITextInit();
	LevelUpLoadPictures();
	PartyLoadIcons();
	UINPCMenuInit();
	UIAutomapInit();
	WpInit();
	UITradeSetStateNone();
	sgpUiAskDialog = NULL;
	sgpUiAskSpin = NULL;
	sgpUiNumberBoxEditBox = NULL;
	sgpUiAskCancelBtn = NULL;
	sgpUiAskButtonOk = NULL;
	sgfUiNumberActive = FALSE;
	UIInvLoadPictures();
	for (i = 0; i < NUM_UI; i++)
		sganUiState[i] = 0;
	UIChangeState(0, 0, 0);
	if (SRegLoadValue("Diablo II", "Mini Panel", 1, &dwMiniPanel) == FALSE || dwMiniPanel == 0)
		UIChangeState(21, UI_TOGGLE, 0);
	UIChangeState(34, 0, 0);
	wsprintfA(szPath, "%s\\UI\\CURSOR\\Pentspin", "DATA\\GLOBAL");
	sghUiPentspin = ArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\CURSOR\\focus16", "DATA\\GLOBAL");
	sghUiFocus16 = ArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\menu\\boxpieces", "DATA\\GLOBAL");
	sghUiBoxCel = ArchiveLoadCel(szPath, 0);
	UIUseItemInit();
	UIDialogInit();
	UIInvLoadNPCTradePictures();
	UILISTBOXLoadSlider();
	UIQuestLogInit();
	UICmdTblInit();
	UIRestartInitMenus();
	CmdInit();
}

void __fastcall UIShutdown(void)
{
	UIChangeState(0, 1, 0);
	UIPanelShutdown();
	if (UnitGetPlayer())
	{
		UISpellselShutdown();
		UISkillstreeUnloadChart();
	}
	D2WinFontDestroy();
	UITextShutdown();
	UIRestartShutdownMiniPanel();
	HelpFreePictures();
	LevelUpFreePictures();
	PartyFreeIcons();
	UINPCMenuShutdown();
	UIAutomapShutdown();
	WpShutdown();
	UITradeCancel();
	UIDestroyNumberBox();
	UIInvUnloadPictures();
	UIUseItemShutdown();
	UIQuestLogShutdown();
	UIInvUnloadTradePictures();
	UIDialogShutdown();
	UILISTBOXUnloadSlider();
	if (sghUiPentspin)
	{
		ArchiveFreeCel(sghUiPentspin);
		sghUiPentspin = NULL;
	}
	if (sghUiFocus16)
	{
		ArchiveFreeCel(sghUiFocus16);
		sghUiFocus16 = NULL;
	}
	if (sghUiBoxCel)
	{
		ArchiveFreeCel(sghUiBoxCel);
		sghUiBoxCel = NULL;
	}
	if (sghUiBuySell)
	{
		ArchiveFreeCel(sghUiBuySell);
		sghUiBuySell = NULL;
	}
	if (sghUiActTitlePic)
	{
		ArchiveFreeCel(sghUiActTitlePic);
		sghUiActTitlePic = NULL;
	}
	UICmdTblShutdown();
	UIRestartShutdownMenus();
	CmdShutdown();
}

void __fastcall UIResetActPanels(void)
{
	UIInvInitColors();
	UIPartySetHintFrameColorRed();
	UIPartySetHintFrameColorBlack();
	UISkillstreeSetTabColor();
	UIPanelInitColorRed();
	UIPanelInitColorGold();
	UIPanelInitBeltBoxColors();
	UIPanelInitColorBlue();
}

void __fastcall UINothing(void)
{
}

DWORD __fastcall UIIdentity(DWORD dwValue)
{
	return dwValue;
}

void __fastcall UIUpperCaseText(Unicode *pwszText)
{
	int nLength;
	int i;

	if (!pwszText)
		return;
	nLength = Unicode::strlen(pwszText);
	for (i = 0; i < nLength; i++)
	{
		pwszText[i] = pwszText[i].toUpper();
	}
}

Unicode * __fastcall UIPrependColorCode(Unicode *pszSrc, int nValue)	/* FIT: inline size: the two locals and the test against 0 make 179 units; 1.10 needs 175 or more, or three callers expand it */
{
	char szNumber[3];
	const Unicode *pwszCode;
	char chColor;

	if (pszSrc[0] == 0)
		return pszSrc;
	Unicode wszText[1024] = {0};
	pwszCode = StrGetStringByIndex(3994);
	Unicode::strcpy(wszText, pwszCode);
	Unicode wszNumber[3];
	chColor = (char)(nValue + '0');
	wsprintfA(szNumber, "%c", chColor);
	Unicode::win2Unicode(wszNumber, szNumber, 2);
	Unicode::strcat(wszText, wszNumber);
	Unicode::strcat(wszText, pszSrc);
	Unicode::strcpy(pszSrc, wszText);
	return pszSrc;
}

/* STAND-IN: dead function (1.14d has it without a caller, 00452270; its own line 876 stands in front of the equal line 895) */
Unicode * __fastcall UIAppendColorCode(Unicode *pszSrc, int nValue)
{
	char szNumber[3];
	Unicode wszNumber[3];

#line 876
	D2ASSERT(Unicode::strlen(pszSrc) < 500);
	Unicode::strcat(pszSrc, StrGetStringByIndex(3994));
	wsprintfA(szNumber, "%c", (char)(nValue + '0'));
	Unicode::win2Unicode(wszNumber, szNumber, 2);
	Unicode::strcat(pszSrc, wszNumber);
	return pszSrc;
}

Unicode * __fastcall UIStripColorCodes(Unicode *pszSrc)
{
	const Unicode *pszCode;
	Unicode *pszFound;
	int nLength;

#line 895
	D2ASSERT(Unicode::strlen(pszSrc) < 500);
	pszCode = StrGetStringByIndex(3994);
	nLength = Unicode::strlen(pszCode);
	for (pszFound = Unicode::strstr(pszSrc, pszCode); pszFound; pszFound = Unicode::strstr(pszSrc, pszCode))
	{
		if (pszFound[nLength].wUnit == 0)
			break;
		memmove(pszFound, &pszFound[nLength + 1], (Unicode::strlen(pszFound) - nLength) * sizeof(Unicode));
	}
	return pszSrc;
}

Unicode * __fastcall UIWrapTextColorCodes(Unicode *pszSrc, int nValue, int nValue2)
{
	char szNumber[4];

	if (*pszSrc == 0)
		return pszSrc;
#line 932
	D2ASSERT(Unicode::strlen(pszSrc) < 500);
	Unicode wszText[512] = {0};
	Unicode wszNumber[3];

	Unicode::strcpy(wszText, StrGetStringByIndex(3994));
	wsprintfA(szNumber, "%d", nValue);
	Unicode::win2Unicode(wszNumber, szNumber, 2);
	Unicode::strcat(wszText, wszNumber);
	Unicode::strcat(wszText, pszSrc);
	Unicode::strcat(wszText, StrGetStringByIndex(3994));
	wsprintfA(szNumber, "%d", nValue2);
	Unicode::win2Unicode(wszNumber, szNumber, 2);
	Unicode::strcat(wszText, wszNumber);
	Unicode::strcpy(pszSrc, wszText);
	return pszSrc;
}

static __inline BOOL UITestNpcMenuOpen(void)
{
	DWORD dwNpcId;

	return UINPCMenuGetActiveId(&dwNpcId);
}

#pragma auto_inline(off)   /* STAND-IN: auto_inline region */

void __fastcall UISetHoverText(const Unicode *pwszText, int nX, int nY, DWORD dwColor)
{
	sgawszUiHover[0].wUnit = 0;
	if (!pwszText)
		return;
	Unicode::strcpy(sgawszUiHover, pwszText);
	sgnUiHoverPosX = nX;
	sgnUiHoverPosY = nY;
	sgdwUiHoverShade = dwColor;
}

/* STAND-IN: dead function: in the image until 1.06b, in 1.14d at the same place */
void __fastcall UISetHoverTextBar(const Unicode *pwszText, int nX, int nY, DWORD dwColor, int nAlign, int nPercent)
{
	D2WinFontSetHoverTextBar(pwszText, nX, nY, dwColor, nAlign, nPercent);
}

void __fastcall UISetTitleText(const Unicode *pwszText, DWORD dwColor)
{
	if (!pwszText)
	{
		sgawszUiTitle[0].wUnit = 0;
		return;
	}
	Unicode::strcpy(sgawszUiTitle, pwszText);
	sgdwUiTitleColor = dwColor;
}

__inline void __fastcall UISetMonNameText(const Unicode *pwszText, DWORD dwColor)
{
	if (!pwszText)
	{
		sgawszUiMonName[0].wUnit = 0;
		return;
	}
	Unicode::strcpy(sgawszUiMonName, pwszText);
	sgdwUiMonNameColor = dwColor;
}

void __fastcall UIDrawTitleText(void)
{
	UNIT *ptUnit;
	int nY;

	ptUnit = SelectFindSelectedUnit();
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		nY = D2WinFontGetHeight() + 39;
		UIDrawCenteredText(sgawszUiTitle, 6, nY, sgdwUiTitleColor);
		if (sgawszUiTitle[0].wUnit != 0 || sgwszUiMonMods[0].wUnit != 0)
			nY += D2WinFontGetHeight();
		UIDrawCenteredText(sgawszUiMonName, 6, nY, sgdwUiMonNameColor);
	}
}

BOOL __fastcall UISetMonsterModsText(UNIT *ptUnit, WORD wKind)
{
	DWORD dwNpc;

	if (ScrollGetSplit() == 3)
		return FALSE;
	if (UINPCMenuGetActiveId(&dwNpc) != 0)
		return FALSE;
	sgwszUiMonMods[0].wUnit = 0;
	if (MonsterIsUnique(ptUnit) == FALSE && MonsterIsMinion(ptUnit) == FALSE)
		return FALSE;
	MonUniqueWriteModsText(ptUnit, sgwszUiMonMods, 256, wKind);
	return TRUE;
}

int __fastcall UICalcLifeBar(UNIT *ptUnit)
{
	BOOL fEnemy;
	int nPercent;
	int nMax;
	int nLife;

	if (!ptUnit || UnitGetType(ptUnit) != UNIT_MONSTER || UnitIsDead(ptUnit) != FALSE)
		return 0;
	nLife = 128;
	fEnemy = UnitCanBeAttacked(ptUnit) && UnitTestSelectEnemy(UnitGetPlayer(), ptUnit);
	nPercent = RosterPetsGetLife(ptUnit->dwId);
	if (fEnemy == FALSE && nPercent > 0)
		nLife = (nPercent << 7) / 100;
	else
	{
		nMax = StatsUnitCalcMaxHp(ptUnit);
		if (nMax != 0)
			nLife = (StatsUnitGetValue(ptUnit, 6, 0) << 7) / nMax;
	}
	return ClientMin(ClientMax(nLife, 2), 128);
}

void __fastcall UIDrawOrFormatItemName(UNIT *ptItem, Unicode *pwszOut, int nSize)
{
	char szNumber[12];

	const Unicode *pwszName;
	DWORD dwColor;
	ITEMSTXT *ptItemStats;
	int nAmount;

	sgnUiTextY -= 16;
	if (!ptItem)
		return;
	pwszName = UnitGetName(ptItem);
	dwColor = 0;
	switch (ITEMSDataGetModType(ptItem))
	{
	case 6:
		dwColor = 9;
		break;
	case 8:
		dwColor = 8;
		break;
	case 9:
		dwColor = 10;
		break;
	case 4:
		dwColor = 3;
		break;
	case 5:
		dwColor = 2;
		break;
	case 7:
		dwColor = 4;
		break;
	default:
#line 1437
		if (ITEMSDataTestFlags(ptItem, 2048) != 0 ||
#line 1441
			ITEMSDataTestFlags(ptItem, 4194304) != 0)
			dwColor = 5;
		break;
	}
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(ptItem));
	if (ptItemStats->quest != 0 && ptItemStats->code != 543647084)
		dwColor = 4;
	Unicode szString[128] = {0};
	if (ITEMSGetType(ptItem) == 4)
	{
		nAmount = StatsUnitGetValue(ptItem, 14, 0);
		Unicode wszNumber[10];

		wsprintfA(szNumber, "%i", nAmount);
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		Unicode::strcpy(szString, wszNumber);
		Unicode::strcat(szString, StrGetStringByIndex(3995));
		Unicode::strcat(szString, pwszName);
		if (!pwszOut)
		{
			D2WinFontSetHoverText(szString, sgnUiTextX, sgnUiTextY, dwColor, 1);
			return;
		}
		UIPrependColorCode(szString, dwColor);
#line 1473
		D2ASSERT(Unicode::strlen(szString) < nSize);
		Unicode::strcpy(pwszOut, szString);
		return;
	}
	Unicode szItemName[128] = {0};
	UIInvWriteItemName(ptItem, szItemName, 256);
	if (!pwszOut)
	{
		D2WinFontSetHoverText(szItemName, sgnUiTextX, sgnUiTextY, dwColor, 1);
		return;
	}
	UIPrependColorCode(szItemName, dwColor);
#line 1484
	D2ASSERT(Unicode::strlen(szItemName) < nSize);
	Unicode::strcpy(pwszOut, szItemName);
}

static __inline void UISetUnitLifeHover(UNIT *ptUnit)
{
	int nPercent;
	int nX;
	int nY;
	const Unicode *pwszName;

	if (UITestNpcMenuOpen() != FALSE)
		return;
	nPercent = UICalcLifeBar(ptUnit);
	nY = sgnUiTextY - 72;
	nX = sgnUiTextX;
	pwszName = UnitGetName(ptUnit);
	D2WinFontSetHoverTextBar(pwszName, nX, nY, 0, 1, nPercent);
}

static __inline void UISetMonsterHoverText(UNIT *ptUnit)
{
	DWORD dwColor;
	DWORD dwClass;
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	int nPercent;
	BOOL fDead;
	RECT tFree;
	int nWidth;
	DWORD eFont;
	WORD wKind;

	eFont = D2WinFontSet(1);
	dwClass = ptUnit->dwClassId;
	ptMonStats = (MONSTATS *)DataTblsGetMonStats(dwClass);
	fDead = FALSE;
	Unicode wszText[2048];
	if (!(ptMonStats->abFlags[MONSTATS_FLAG_interact >> 3] & gdwBitMasks[MONSTATS_FLAG_interact & 7]) && (ptMonStats->abFlags[MONSTATS_FLAG_killable >> 3] & gdwBitMasks[MONSTATS_FLAG_killable & 7]) && ptMonStats->NameStr != 0)
	{
		ptMonStats2 = MonStatsGetMonStats2(ptUnit->dwClassId);
		if (ptMonStats2)
			sgnUiTextY -= ptMonStats2->pixHeight;
		Unicode::strcpy(wszText, StrGetStringByIndex(3995));
		Unicode::strcat(wszText, StrGetStringByIndex(3995));
		Unicode::strcat(wszText, UnitGetName(ptUnit));
		Unicode::strcat(wszText, StrGetStringByIndex(3995));
		if (ptUnit->dwMode == 12)
		{
			if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)) != FALSE)
				return;
			fDead = TRUE;
			if (StrGetUseLanguage() == 0)
			{
				Unicode::strcat(wszText, StrGetStringByIndex(2315));
				Unicode::strcat(wszText, StrGetStringByIndex(3995));
			}
			else
			{ char szParen[2];
				Unicode wszParen[2];
				strcpy(szParen, "(");
				Unicode::win2Unicode(wszParen, szParen, 2);
				Unicode::strcat(wszText, wszParen);
				Unicode::strcat(wszText, StrGetStringByIndex(2315));
				strcpy(szParen, ")");
				Unicode::win2Unicode(wszParen, szParen, 2);
				Unicode::strcat(wszText, wszParen);
				Unicode::strcat(wszText, StrGetStringByIndex(3995));
			}
		}
		Unicode::strcat(wszText, StrGetStringByIndex(3995));
		nPercent = UICalcLifeBar(ptUnit);
		dwColor = 0;
		if (MonsterIsUnique(ptUnit) != FALSE)
			dwColor = 4;
		if (MonsterIsChampion(ptUnit) != FALSE)
			dwColor = 3;
		if (fDead != FALSE)
			dwColor = 1;
		if (dwClass == 243 || dwClass == 333 || dwClass == 242 || dwClass == 211 || dwClass == 544 || dwClass == 570 || dwClass == 229)
			dwColor = 4;
		if (UIGetFreeScreenRect(&tFree) == FALSE)
		{
			D2WinFontSet(eFont);
			return;
		}

		nWidth = D2WinFontGetTextWidth(wszText);
		D2WinFontSetHoverTextBar(wszText, ((tFree.left + tFree.right) >> 1) - (nWidth >> 1), 32, dwColor, 0, nPercent);
		if (fDead == FALSE)
		{
			ptMonStats = (MONSTATS *)DataTblsGetMonStats(ptUnit->dwClassId);
			wKind = 0;
			if (MonsterRegionUnitIsDemon(ptUnit) != 0)
				wKind = 10078;
			else if (MonsterRegionUnitIsUndead(ptUnit) != FALSE)
				wKind = 10077;
			if (UISetMonsterModsText(ptUnit, wKind) == FALSE)
			{
				if (wKind != 0)
				{
					Unicode wszTitle[512];

					Unicode::strcpy(wszTitle, StrGetStringByIndex(wKind));
					Unicode::strcat(wszTitle, StrGetStringByIndex(3995));
					if (ptMonStats->DescStr != 5382)
						Unicode::strcat(wszTitle, StrGetStringByIndex(ptMonStats->DescStr));
					UISetTitleText(wszTitle, dwColor);
				}
				else if (ptMonStats->DescStr != 5382)
					UISetTitleText(StrGetStringByIndex(ptMonStats->DescStr), dwColor);
			}
			UISetMonsterImmunities(ptUnit);
		}
		else
			sgwszUiMonMods[0].wUnit = 0;
	}
	else
	{
		sgwszUiMonMods[0].wUnit = 0;
		if (UITestNpcMenuOpen() != FALSE || UITextIsScrollUp() != FALSE)
		{
			D2WinFontSet(eFont);
			return;
		}
		ptMonStats2 = MonStatsGetMonStats2(ptUnit->dwClassId);
		if (ptMonStats2)
			sgnUiTextY -= ptMonStats2->pixHeight;
		D2WinFontSetHoverText(UnitGetName(ptUnit), sgnUiTextX, sgnUiTextY, 0, 1);
	}
	D2WinFontSet(eFont);
}

void __fastcall UIUpdateUnitHoverText(UNIT *ptUnit)
{

	DWORD dwColor;
	DWORD dwOwner;
	DWORD dwClass;
	const char *pszOwner;
	int nPercent;
	int nX;
	int nY;

	const Unicode *pwszName;
	const Unicode *pwszLevel;
	BYTE bFlags;
	WORD wClass;
	DWORD dwLevel;
	LEVELDATAREC *ptLevel;
	GAMEROOM *hRoom;
	LVLWARPTXT *ptWarp;
	OBJECTSTXT *ptObject;
	char szOwner[128];

	if (ScrollGetSplit() == 3)
		return;
	if (!ptUnit)
		return;
	if (UnitGetType(ptUnit) == UNIT_ROOMTILE && (int)UnitGetProximityMetric(ptUnit, UnitGetPlayer()) > 100)
		return;
	if (UISetHoverTextPos(ptUnit) == FALSE)
		return;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		{
			Unicode wszName[128];
			DWORD dwPercent;
			DWORD dwNameColor;

			UIGetPlayerHoverName(ptUnit, &dwPercent, &dwNameColor, wszName, 128);
			D2WinFontSetHoverTextBar(wszName, sgnUiTextX, sgnUiTextY - 72, dwNameColor, 1, dwPercent);
		}
		return;

	case UNIT_ITEM:
		if (sganUiState[13] != 0)
			return;
		UIDrawOrFormatItemName(ptUnit, NULL, 0);
		return;

	case UNIT_MONSTER:
		if (ptUnit->dwClassId == 417 || ptUnit->dwClassId == 418)
		{
			struct MONSTATS *ptMonStats = DataTblsGetMonStats(ptUnit->dwClassId);

			if (ptMonStats)
			{
				MonsterSetName(ptUnit, StrGetStringByIndex(ptMonStats->NameStr));
				UISetUnitLifeHover(ptUnit);
			}
			sgawszUiTitle[0].wUnit = 0;
			sgawszUiMonName[0].wUnit = 0;
			sgwszUiMonMods[0].wUnit = 0;
			return;
		}
		if (UnitHasLifeBarOnly(ptUnit) != 0)
		{
			UISetUnitLifeHover(ptUnit);
			sgawszUiTitle[0].wUnit = 0;
			sgawszUiMonName[0].wUnit = 0;
			sgwszUiMonMods[0].wUnit = 0;
			return;
		}
		if (ptUnit->dwClassId == 356)
		{
			Unicode wszName[128];

			dwOwner = RosterPetsGetOwnerId(ptUnit->dwId);
			if (dwOwner != 0xFFFFFFFF)
			{
				if (ptUnit->dwMode == 0 || ptUnit->dwMode == 12)
					return;
				pszOwner = RosterGetNameById(dwOwner);
				if (pszOwner)
				{
					Unicode::toUnicode(wszName, pszOwner, 128);
					nPercent = (RosterGetLifeNotOwn(dwOwner) << 7) / 100;
					dwColor = 0;
					if (RosterTestHostileBetween(UnitGetId(UnitGetPlayer()), dwOwner) != FALSE)
						dwColor = 1;
					D2WinFontSetHoverTextBar(wszName, sgnUiTextX, sgnUiTextY - 72, dwColor, 1, nPercent);
					return;
				}
			}
		}
		UISetMonsterHoverText(ptUnit);
		break;

	case UNIT_OBJECT:
		{
			Unicode wszUnused[128];
			Unicode wszName[256];
			Unicode wszLevel[128] = { 0 };

			if (UITestNpcMenuOpen() != FALSE)
				return;
			if (UITextIsScrollUp() == 1)
				return;
			pwszName = UnitGetName(ptUnit);
			wClass = (WORD)UnitGetClass(ptUnit);
			nY = (int)UnitGetObjectNameOffset(ptUnit);
			ptObject = ObjTblsGetObject(wClass);
			bFlags = ptObject->SubClass;
			if (bFlags & 4)
			{
				Unicode wszOwner[128];

				dwLevel = ((COBJECTDATA *)ptUnit->pTypeData)->field_04;
				ptLevel = LvlTblsGetLevelData(dwLevel);
				if (ptLevel)
				{
					if (dwLevel == 8)
					{
						if (QuestsGetState(0, 1) != 0)
							pwszLevel = StrGetStringByIndex(5048);
						else
							pwszLevel = StrGetStringByIndex(5047);
					}
					else
						pwszLevel = ptLevel->wszLevelName;
				}
				else
					pwszLevel = StrGetStringByIndex(5389);
				Unicode::strcpy(wszLevel, pwszLevel);
				if (gnGameType != 0 && gnGameType != 1)
				{
					pszOwner = RosterFindNameByBoundId(ptUnit->dwId);
					if (pszOwner)
					{
						sprintf(szOwner, " (%s) ", pszOwner);
						Unicode::win2Unicode(wszOwner, szOwner, 128);
						Unicode::strcat(wszLevel, wszOwner);
					}
					else if (strlen(ObjectGetOwnerName(ptUnit)) != 0)
					{
						sprintf(szOwner, " (%s) ", ObjectGetOwnerName(ptUnit));
						Unicode::win2Unicode(wszOwner, szOwner, 128);
						Unicode::strcat(wszLevel, wszOwner);
					}
				}
				D2WinFontSetHoverText(wszLevel, sgnUiTextX, sgnUiTextY + nY, 0, 1);
				return;
			}
			if (bFlags & 128)
				return;
			if (bFlags & 64)
			{
				pwszName = UnitGetName(ptUnit);
				hRoom = UnitGetPathRoom(ptUnit);
				if (!hRoom)
					return;
				ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
				UITextCopy(wszName, pwszName);
				UITextAppend(wszName, StrGetStringByIndex(3995));
				UITextAppend(wszName, StrGetStringByIndex(3998));
				UITextAppend(wszName, StrGetStringByKey(ptLevel->LevelName));
				D2WinFontSetHoverText(wszName, sgnUiTextX, sgnUiTextY + nY, 0, 1);
				return;
			}
			D2WinFontSetHoverText(pwszName, sgnUiTextX, sgnUiTextY + nY, 0, 1);
		}
		return;

	case UNIT_MISSILE:
		return;

	case UNIT_ROOMTILE:
		{
			hRoom = UnitGetPathRoom(ptUnit);
			dwClass = ptUnit->dwClassId;
			dwLevel = DungeonRoomGetVisLevel(hRoom, dwClass);
			ptLevel = LvlTblsGetLevelData(dwLevel);
			if (!ptLevel)
				return;
			ptWarp = (LVLWARPTXT *)DungeonRoomGetUnitWarpDef(hRoom, ptUnit);
			if (!ptWarp)
				return;
			nX = (int)((DWORD)ptWarp->SelectDX >> 1) + ptWarp->SelectX + sgnUiTextX;
			nY = (int)((DWORD)ptWarp->SelectDY >> 1) + ptWarp->SelectY + sgnUiTextY;
			Unicode wszWarp[200] = { 0 };
			pwszLevel = ptLevel->wszLevelWarp;
			if (dwLevel == 8)
			{
				if (QuestsGetState(0, 1) != 0)
					pwszLevel = StrGetStringByIndex(5086);
				else
					pwszLevel = StrGetStringByIndex(5085);
			}
			UITextCopyN(wszWarp, pwszLevel, 199);
			D2WinFontSetHoverText(wszWarp, nX, nY, 0, 1);
		}
		return;
	}
}

#pragma pack(push, 1)
struct UIIMMUNITY
{
	int nStat;
	WORD wString;
	int nColor;
};
#pragma pack(pop)

static const UIIMMUNITY sgatUiImmunities[6] = { { 36, 10085, 4 }, { 37, 10086, 8 }, { 39, 10081, 1 }, { 41, 10083, 9 }, { 43, 10082, 3 }, { 45, 10084, 2 } };
extern const int scnUiImmunities = 6;
static const BOOL sgafUiAutoClose[NUM_UI] = { 0, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1 };
static void __fastcall UISetMonsterImmunities(UNIT *ptUnit)
{
	const Unicode *pwszSpace;
	const Unicode *pwszComma;
	int i;

	pwszSpace = StrGetStringByIndex(3995);
	pwszComma = StrGetStringByIndex(3852);
	Unicode wszText[256];
	wszText[0].wUnit = 0;
	for (i = 0; i < 6; i++)
	{
		if (StatsUnitGetValue(ptUnit, sgatUiImmunities[i].nStat, 0) >= 100)
		{
			Unicode wszName[256];

			if (wszText[0].wUnit != 0)
			{
				Unicode::strcat(wszText, pwszComma);
				Unicode::strcat(wszText, pwszSpace);
			}
			Unicode::strcpy(wszName, StrGetStringByIndex(sgatUiImmunities[i].wString));
			UIPrependColorCode(wszName, sgatUiImmunities[i].nColor);
			Unicode::strcat(wszText, wszName);
		}
	}
	UISetMonNameText(wszText, 4);
}

static void __fastcall UIGetPlayerHoverName(UNIT *ptUnit, DWORD *pnPercent, DWORD *pdwColor, Unicode *pwszText, int nMax)
{
	const char *pszName;
	DWORD dwId;

	pszName = RosterGetPlayerName(ptUnit);
	if (ptUnit && ptUnit->dwMode == 17)
	{
		*pnPercent = 0;
		Unicode wszName[128];

		Unicode::win2Unicode(wszName, pszName, 128);
		Unicode::Personalize(pwszText, wszName, StrGetStringByIndex(2315), nMax, (ELANGUAGE)StrGetUseLanguage());
		*pdwColor = 1;
		return;
	}
	*pnPercent = (DWORD)((RosterGetLifeNotOwn(UnitGetId(ptUnit)) << 7) / 100);
	*pdwColor = 0;
	dwId = UnitGetId(ptUnit);
	if (RosterTestHostileBetween(UnitGetId(UnitGetPlayer()), dwId) != FALSE)
		*pdwColor = 1;
	Unicode::win2Unicode(pwszText, pszName, 128);
}

static __inline int UIDrawBoxSide(D2CELCONTEXT *ptCelContext, int nPiece, int nFirstFrame, int nX, int nY, int nEnd)
{
	for (; nY < nEnd; nY += 12)
	{
		nPiece++;
		ptCelContext->dwFrame = nPiece % 3 + nFirstFrame;
		D2GfxScaleDrawCel(ptCelContext, nX, nY, -1, 5, 0);
	}
	return nPiece;
}

void __fastcall UIDrawBoxFrame(RECT *ptRect)
{
	D2CELCONTEXT tCelContext;
	int nLeft;
	int nTop;
	int nCornerY;
	int nRight;
	int nBottom;
	int nCornerX;
	int nPiece;
	int nX;
	int nWidth;
	int nHeight;

	nHeight = ptRect->bottom - ptRect->top;
	nWidth = ptRect->right - ptRect->left;
	nTop = ptRect->top;
	nLeft = ptRect->left;
	nRight = nLeft + nWidth + 1;
	nBottom = nTop + nHeight + 1;
	nPiece = 0;
	memset(&tCelContext, 0, sizeof(tCelContext));
	nCornerX = nRight - 12;
	tCelContext.hCelFile = sghUiBoxCel;
	tCelContext.dwDirection = 0;
	for (nX = nLeft + 12; nX < nCornerX - 1; nX += 12)
	{
		nPiece++;
		tCelContext.dwFrame = nPiece % 6 + 2;
		D2GfxScaleDrawCel(&tCelContext, nX, nTop + 12, -1, 5, 0);
	}
	for (nX = nLeft + 13; nX < nCornerX - 1; nX += 12)
	{
		nPiece++;
		tCelContext.dwFrame = nPiece % 6 + 16;
		D2GfxScaleDrawCel(&tCelContext, nX, nBottom + 10, -1, 5, 0);
	}
	nCornerY = nTop + 12;
	nPiece = UIDrawBoxSide(&tCelContext, nPiece, 10, nLeft - 4, nCornerY + 10, nBottom - 1);
	nPiece = UIDrawBoxSide(&tCelContext, nPiece, 13, nRight - 7, nCornerY + 12, nBottom - 1);
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, nLeft, nCornerY, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, nCornerX, nCornerY, -1, 5, 0);
	tCelContext.dwFrame = 8;
	D2GfxScaleDrawCel(&tCelContext, nLeft, nBottom + 1, -1, 5, 0);
	tCelContext.dwFrame = 9;
	D2GfxScaleDrawCel(&tCelContext, nCornerX, nBottom + 1, -1, 5, 0);
}

void __fastcall UIDrawHoverText(void)
{
	int nWidth;
	int nHeight;
	int nX;
	int nY;
	int i;

	if (Unicode::strlen(sgawszUiHover) == 0)
		return;
	nWidth = D2WinFontGetTextWidth(sgawszUiHover) + 8;
	nHeight = (int)D2WinFontGetHeight() + 7;
	nX = sgnUiHoverPosX - (nWidth >> 1);
	nY = sgnUiHoverPosY + 2;
	if (nX < 0)
		nX = 0;
	if (nX + nWidth > gnScreenWidth)
		nX = gnScreenWidth - nWidth;
	if (nY - nHeight < 0)
		nY = nHeight;
	if (nY > gnScreenHeight - 31)
		nY = gnScreenHeight - 31;
	D2WinFontDrawText(sgawszUiHover, nX, nY - 2, 0, 1);
	for (i = 0; i < 40; i++)
		((DWORD *)sgawszUiHover)[i] = 0;
}

void __fastcall UIDrawMonsterModsText(void)
{
	UNIT *ptUnit;
	DWORD dwColor;
	int nY;

	if (Unicode::strlen(sgwszUiMonMods) != 0)
	{
		ptUnit = SelectFindSelectedUnit();
		if (UnitGetType(ptUnit) == UNIT_MONSTER)
		{
			dwColor = 0;
			if (MonsterIsUnique(ptUnit) != FALSE)
				dwColor = 4;
			if (MonsterIsChampion(ptUnit) != FALSE)
				dwColor = 3;
			nY = D2WinFontGetHeight() + 39;
			UIDrawCenteredText(sgwszUiMonMods, 6, nY, dwColor);
		}
	}
}

void __fastcall UIDrawRosterSortKey(void);

static __inline BOOL UISetHoverTextPos(UNIT *ptUnit)
{
	int nScreenX;
	int nScreenY;
	int nX;
	int nY;

	if (D2GfxGetPerspective() != FALSE)
	{
		nX = UnitGetXFixed(ptUnit);
		nY = UnitGetYFixed(ptUnit);
		if (D2GfxScaleTestPerspectiveRange(nX, nY) == FALSE)
			return FALSE;
		D2GfxScaleProjectPoint(nX, nY, 0, &nScreenX, &nScreenY);
		switch (ScrollGetSplit())
		{
		case 1:
			nScreenX -= gnScreenWidth / 4;
			break;
		case 2:
			nScreenX += gnScreenWidth / 4;
			break;
		}
		sgnUiTextX = nScreenX;
		sgnUiTextY = nScreenY + 16;
	}
	else
	{
		sgnUiTextX = UnitGetScreenX(ptUnit) - ScrollGetOffsetX();
		sgnUiTextY = UnitGetScreenY(ptUnit) - ScrollGetOffsetY();
	}
	return TRUE;
}

static __inline void __fastcall UIDrawLevelPicture(void)
{
	char szPath[MAX_PATH];
	GAMEROOM *hRoom;
	int nLevel;
	LEVELDATAREC *ptLevel;
	int i;

	hRoom = UnitGetControlRoom();
	if (!hRoom)
	{
		if (sghUiActTitlePic)
		{
			ArchiveFreeCel(sghUiActTitlePic);
			sghUiActTitlePic = NULL;
		}
	}
	else
	{
		nLevel = DungeonRoomGetLevelId(hRoom);
		if (nLevel != sgnUiActLevel)
		{
			PartyInitColors(TRUE);
			if (sghUiActTitlePic)
			{
				ArchiveFreeCel(sghUiActTitlePic);
				sghUiActTitlePic = NULL;
			}
			sgnUiActPicTime = sgnUiActLevel ? 0 : 120;
			sgnUiActLevel = nLevel;
		}
		if (sgnUiActPicTime >= 120)
		{
			if (sghUiActTitlePic)
			{
				ArchiveFreeCel(sghUiActTitlePic);
				sghUiActTitlePic = NULL;
			}
			return;
		}
		{ char szAct[32];
			char szLanguage[4];
			sgnUiActPicTime++;
			ptLevel = LvlTblsGetLevelData(nLevel);
			if (nLevel >= 109)
				strcpy(szAct, "EXPANSION");
			else
				sprintf(szAct, "ACT%d", DrlgGetActNum(nLevel) + 1);
			StrGetLanguageName(szLanguage, 0);
			sprintf(szPath, "%s\\UI\\%s\\%s\\%s", "DATA\\LOCAL", szLanguage, szAct, ptLevel->EntryFile);
			for (i = 0; i < sgnUiQuestPics; i++)
			{
				if (nLevel == sgatUiQuestPics[i].nLevel && QuestsGetState(0, sgatUiQuestPics[i].nQuest) != 0)
				{
					sprintf(szPath, "%s\\UI\\%s\\ACT1\\%s", "DATA\\LOCAL", szLanguage, sgatUiQuestPics[i].szName);
					break;
				}
			}
			if (!sghUiActTitlePic)
				sghUiActTitlePic = ArchiveLoadCel(szPath, 0);
			D2WinFontDrawCelFile(sghUiActTitlePic, gnScreenWidth / 2, gnScreenHeight / 2 - 140, 1, 5, 1);
		}
	}
}

void __fastcall UIDrawProgressStates(void)
{
	UNIT *ptPlayer;
	PTSTATESTXT ptStatesTxt;
	int nX;
	int nY;
	int nState;
	int nStat;
	int i;

	if (!ghAct)
		return;
	if (!UnitGetPlayer())
		return;
	if (!UnitGetPathRoom(UnitGetPlayer()))
		return;
	if (sgfUiDrawProgress == FALSE)
		return;
	nY = gnScreenHeight - sgnUiProgressBottom;
	nX = gnScreenWidth - sgnUiProgressRight;
	if (D2GfxGetResolution() == 2)
		nY = gnScreenHeight - sgnUiProgressBottomHigh;
	ptPlayer = UnitGetPlayer();
	for (i = 0; i < sgptDataTables->tStatesPgsv.nCount; i++)
	{
		nState = sgptDataTables->tStatesPgsv.pwStates[i];
		if (StatsGetState(ptPlayer, nState) == 0)
			continue;
		if (!StatsFindListByState(ptPlayer, nState))
			continue;
		ptStatesTxt = DataTblsGetStates(nState);
		if (ptStatesTxt && (ptStatesTxt->abFlags[STATESTXT_FLAG_pgsv >> 3] & gdwBitMasks[STATESTXT_FLAG_pgsv & 7]) && ptStatesTxt->pgsvoverlay > 0 && ptStatesTxt->pgsvoverlay < sgptDataTables->nNumOverlays && ptStatesTxt->stat >= 0 && ptStatesTxt->stat <= sgptDataTables->nNumStats)
		{
			nStat = StatsUnitGetValue(ptPlayer, ptStatesTxt->stat, 0);
			if (nStat > 0 && nStat <= 3)
			{
				GfxDrawOverlayAt(ptPlayer, ptStatesTxt->pgsvoverlay + nStat - 1, nX, nY);
				nX -= sgnUiProgressStep;
			}
		}
	}
}

static __inline void UIDrawPanels(DWORD hView)
{
	int i;

	PartyUpdatePanel();
	if (sganUiState[19] != 0)
	{
		PartyDrawIcons();
	}
	if (sganUiState[36] != 0)
	{
		UIInvDrawHirelingPanel();
	}
	if (sganUiState[37] != 0)
	{
		UIInvDrawRecipeScroll();
	}
	if (sganUiState[15] != 0)
	{
		UIQuestLogDraw();
	}
	if (sganUiState[1] != 0 || sganUiState[12] != 0 || sganUiState[14] != 0 || sganUiState[25] != 0 || sganUiState[26] != 0 || sganUiState[28] != 0 || sganUiState[29] != 0)
	{
		UIInvDrawPanel();
	}
	if (sganUiState[23] != 0)
	{
		UITradeUpdateFrame();
		UIInvDrawPanel();
	}
	UIDrawProgressStates();
	if (sganUiState[4] != 0)
	{
		UISkillstreeDrawPanel();
	}
	if (sganUiState[2] != 0)
	{
		UICharDraw();
	}
	if (sganUiState[22] != 0)
	{
		UIPartyDraw();
	}
	if (sgpUiAskDialog)
	{
		UIDialogDraw(sgpUiAskDialog);
	}
	if (sganUiState[16] != 0)
	{
		UITextDrawScroll();
	}
	if (sganUiState[20] != 0)
	{
		WpDraw();
	}
	if (sganUiState[33] != 0)
	{
		HelpLoadPictures();
		HelpDrawBackground();
	}
	UIPanelDraw();
	if (sganUiState[3] != 0)
	{
		UISpellselDraw();
	}
	if (sganUiState[31] != 0)
	{
		UIPanelSetBeltRowsOpen();
	}
	LevelUpUpdateButtons();
	if (sganUiState[34] != 0)
	{
		HelpDrawHint();
	}
	if (sganUiState[6] != 0)
	{
		LevelUpDrawStatsButton();
	}
	else
	{
		LevelUpDrawStatsButtonOff();
	}
	if (sganUiState[7] != 0)
	{
		LevelUpDrawSkillsButton();
	}
	else
	{
		LevelUpDrawSkillsButtonOff();
	}
	if (sganUiState[17] != 0)
	{
		UIQuestLogDrawOpenButton();
	}
	UIPanelDrawGlobeText();
	if (sganUiState[21] != 0)
	{
		UIRestartDrawMiniPanel();
	}
	if (sganUiState[5] != 0)
	{
		ChatDrawLine();
	}
	if (sganUiState[33] != 0)
	{
		for (i = 0; i < NUM_UI; i++)
		{
			if (sganUiState[i] == 1 && sgafUiAutoClose[i] == 1)
			{
				UIChangeState(i, 1, 0);
				if (i == 25 || i == 1)
				{
					UIInvClearDescAndSelection();
				}
			}
		}
		UIChangeState(33, UI_TOGGLE, 0);
		HelpDrawScreen();
	}
	if (sganUiState[13] != 0 && ScrollGetSplit() != 3)
	{
		UIShowItemsDraw();
		if (GameGetGameType() != 0)
		{
			UnitWalkPlayers(UIOnUnitHoverName);
		}
	}
	if (sganUiState[8] != 0)
	{
		UINPCMenuUpdate();
	}
	if (sganUiState[14] != 0)
	{
		UIUseItemDrawPanel();
	}
	UIPanelDrawHostilePic();
	UITextDraw(hView);
	D2WinFontDrawHoverText();
}

static __inline void UIClearMonsterTexts(void)
{
	sgawszUiTitle[0].wUnit = 0;
	sgawszUiMonName[0].wUnit = 0;
}

void __fastcall UIDraw(DWORD hView)
{
	char szNumber[12];

	DWORD dwId;
	UNIT *ptUnit;
	int nY;
	DWORD dwColor;
	ROSTERINFO *ptRoster;
	int nNumber;

	if (sganUiState[18] != 0)
		return;
	if (D2GfxGetResolution() == 2)
	{
		gnUiPanelX = 80;
		gnUiPanelY = -60;
	}
	else
	{
		gnUiPanelX = 0;
		gnUiPanelY = 0;
	}
	D2WinFontSetHoverText(0, 0, 0, 0, 0);
	UIClearMonsterTexts();
	if (sganUiState[9] != 0)
		UIRestartDrawMenu();
	if (sganUiState[11] != 0)
		CmdDrawScreen();
	UIUpdateUnitHoverText(SelectFindSelectedUnit());
	if (sganUiState[35] != 0 && ScrollGetSplit() != 3)
	{
		dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
		if (dwId != 0xFFFFFFFF && RosterPetsFindInfo(dwId)->field_08 == 1)
		{
			ptUnit = UnitGetFromId(dwId, 1);
			if (ptUnit)
			{
				if (UISetHoverTextPos(ptUnit) != FALSE)
				{
					DWORD dwNpcId;

					if (UINPCMenuGetActiveId(&dwNpcId) == 0)
						UISetHoverText(UnitGetName(ptUnit), sgnUiTextX, sgnUiTextY - 72, UICalcLifeBar(ptUnit));
				}
			}
		}
	}
	if (sganUiState[1] == 0 && sganUiState[12] == 0 && sganUiState[14] == 0)
	{
		UIPanelDrawDurability();
		UIPanelDrawHandWarnings();
	}
	if (sganUiState[10] != 0 && ScrollGetSplit() != 3)
		UIAutomapDraw();
	UIDrawLevelPicture();
	UIDrawPanels(hView);
	ptUnit = SelectFindSelectedUnit();
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		nY = D2WinFontGetHeight() + 39;
		UIDrawCenteredText(sgawszUiTitle, 6, nY, sgdwUiTitleColor);
		if (sgawszUiTitle[0].wUnit != 0 || sgwszUiMonMods[0].wUnit != 0)
			nY += D2WinFontGetHeight();
		UIDrawCenteredText(sgawszUiMonName, 6, nY, sgdwUiMonNameColor);
	}
	UIDrawHoverText();
	if (Unicode::strlen(sgwszUiMonMods) != 0)
	{
		ptUnit = SelectFindSelectedUnit();
		if (UnitGetType(ptUnit) == UNIT_MONSTER)
		{
			dwColor = 0;
			if (MonsterIsUnique(ptUnit) != FALSE)
				dwColor = 4;
			if (MonsterIsChampion(ptUnit) != FALSE)
				dwColor = 3;
			nY = D2WinFontGetHeight() + 39;
			UIDrawCenteredText(sgwszUiMonMods, 6, nY, dwColor);
		}
	}
	if (EnvTestFlagsSecondBit() != 0)
	{
		ptUnit = UnitGetPlayer();
		if (ptUnit)
		{
			ptRoster = RosterFindEntry(ptUnit->dwId);
			if (ptRoster)
			{
				nNumber = RosterGetSortKey(ptRoster);
				Unicode wszNumber[12];

				wsprintfA(szNumber, "%d", nNumber);
				Unicode::win2Unicode(wszNumber, szNumber, 12);
				D2WinFontDrawText(wszNumber, 600, 25, 4, 0);
			}
		}
	}
	UIDrawDeathScreens();
	QuestsFXDrawGameEndsText();
}

static void __fastcall UIDrawCenteredText(const Unicode *pwszText, DWORD dwFont, int nY, DWORD dwColor)
{
	RECT tFree;

	DWORD dwOldFont;
	int nWidth;

	Unicode wszText[128];

	if (UIGetFreeScreenRect(&tFree) == FALSE)
		return;
	if (!pwszText)
		return;
	dwOldFont = D2WinFontSet(dwFont);
	Unicode::strcpy(wszText, pwszText);
	nWidth = D2WinFontGetTextWidth(wszText);
	D2WinFontDrawText(wszText, ((tFree.left + tFree.right) >> 1) - (nWidth >> 1), nY, dwColor, 1);
	D2WinFontSet(dwOldFont);
}
#pragma auto_inline(on)

static void __fastcall UIDrawDeathScreens(void)
{
	char szLanguage[4];
	char szPath[MAX_PATH];

	UNIT *ptPlayer;
	DWORD dwLost;
	int nY;
	int nWidth;
	int nX;
	BOOL fText;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	if (UnitIsDead(ptPlayer) != FALSE)
	{
		nY = gnScreenHeight / 2 - 94;
		StrGetLanguageName(szLanguage, 0);
		if (!sghUiDiedHardcore)
		{
			sprintf(szPath, "%s\\UI\\%s\\youdiedhardcore", "DATA\\LOCAL", szLanguage);
			sghUiDiedHardcore = ArchiveLoadCel(szPath, 0);
		}
		if (sghUiDiedHardcore)
			D2WinFontDrawCelFile(sghUiDiedHardcore, gnScreenWidth / 2, nY, 1, 5, 1);
		sgfUi10143714 = TRUE;
		nY += 48;
		if (!sghUiDiedInst)
		{
			sprintf(szPath, "%s\\UI\\%s\\youdiedinst", "DATA\\LOCAL", szLanguage);
			sghUiDiedInst = ArchiveLoadCel(szPath, 0);
		}
		if (sghUiDiedInst)
			D2WinFontDrawCelFile(sghUiDiedInst, gnScreenWidth / 2, nY, 1, 5, 1);
		Unicode wszText[256];

		fText = TRUE;
		if (ClientTestHardcore() != 0)
			Unicode::strcpy(wszText, StrGetStringByIndex(5096));
		else if (StatsUnitGetValue(ptPlayer, 175, 0) == 0)
			fText = FALSE;
		else
		{
			dwLost = StatsUnitGetValue(ptPlayer, 175, 0);
			Unicode::sprintf(256, wszText, StrGetStringByIndex(5094), dwLost);
		}
		if (fText != FALSE)
		{
			nY += 48;
			D2WinFontSet(2);
			nWidth = D2WinFontGetTextWidth(wszText);
			nX = gnViewWidth / 2 - nWidth / 2;
			D2WinFontDrawText(wszText, nX, nY, 1, 1);
		}
		if (GameGetDifficulty() <= 0)
			return;
		if (ClientTestHardcore() != 0)
			return;
		D2WinFontSet(2);
		nWidth = D2WinFontGetTextWidth(StrGetStringByIndex(5095));
		nX = gnViewWidth / 2 - nWidth / 2;
		D2WinFontDrawText(StrGetStringByIndex(5095), nX, nY + 48, 1, 1);
	}
	else
		sgfUi10143714 = FALSE;
}

static void __fastcall UIOnUnitHoverName(UNIT *ptUnit)
{
	POINT tSquare;
	int nViewX;
	int nViewY;
	GAMERECTLTRB tRect;

	DWORD dwOut1;
	DWORD dwOut2;
	RECT tView;

	int nSplit;

	nSplit = ScrollGetSplit();
	if (nSplit == 3)
		return;
	if (ptUnit == UnitGetPlayer())
		return;
	ViewGetRect(sgdwView, &tRect.left, &tRect.top, &tRect.right, &tRect.bottom);
	ViewGetPosition(sgdwView, &nViewX, &nViewY);
	SetRect(&tView, nViewX, nViewY, nViewX + tRect.right - tRect.left, nViewY + tRect.bottom - tRect.top);
	UnitGetScreenPosition(ptUnit, &tSquare);
	tSquare.y = tSquare.y + (-70 - tView.top);
	tSquare.x -= tView.left;
	switch (nSplit)
	{
	case 1:
		tSquare.x += -(gnScreenWidth / 4);
		if (tSquare.x > gnScreenWidth / 2)
			return;
		break;
	case 2:
		tSquare.x += gnScreenWidth / 4;
		if (tSquare.x < gnScreenWidth / 2)
			return;
		break;
	}
	if (tSquare.y <= 0 || tSquare.y >= gnScreenWidth || tSquare.x <= -50 || tSquare.x >= gnScreenHeight + 50)
		return;
	Unicode wszText[128];

	UIGetPlayerHoverName(ptUnit, &dwOut1, &dwOut2, wszText, 128);
}

void __fastcall UIInitPanel(DWORD nUIId)
{
	switch (nUIId)
	{
	case 10:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
		sgfUi101436e0 = TRUE;
		break;
	case 0:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010b9f8, 4);
		break;
	case 3:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010baf8, 1);
		break;
	case 4:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bae0, 2);
		break;
	case 2:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb08, 2);
		break;
	case 1:
		UIInvCloseNPCTrade();
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010ba28, 4);
		break;
	case 5:
		ChatRegister();
		UICmdTblRegisterKeyHandlers(0, 1);
		if (sganUiState[10] != 0)
			WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
		ChatOnOpen();
		break;
	case 6:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb50, 2);
		break;
	case 19:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb68, 1);
		break;
	case 7:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb78, 2);
		break;
	case 9:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb90, 7);
		SelectSetUnitHeld(NULL);
		break;
	case 11:
		CmdOnPanelOpenClose(1);
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bbe8, 13);
		if (GameHasWheel() != FALSE || GameHasMsWheel() != FALSE)
			WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bca0, 1);
		break;
	case 12:
		UICmdTblRegisterKeyHandlers(2, 1);
		UIInvOpenNPCTrade();
		UISetPanelKeys(&sgtUiKeys6fba94b8);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010ba58, 8);
		break;
	case 15:
		UISetPanelKeys(&sgtUiKeys6fba96d8);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd20, 7);
		break;
	case 17:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcf0, 4);
		break;
	case 16:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bd78, 2);
		break;
	case 20:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bd90, 5);
		break;
	case 21:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010be00, 2);
		break;
	case 22:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010be18, 2);
		UIPartyRebuildRows();
		break;
	case 23:
		UICmdTblRegisterKeyHandlers(0, 1);
		UITradeSetPanelOpened();
		UIInvClearOpeningFlag();
		UISetPanelKeys(&sgtUiKeys6fba9788);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010be30, 13);
		break;
	case 25:
		UICmdTblRegisterKeyHandlers(2, 1);
		UIInvLoadBankPicture();
		UISetPanelKeys(&sgtUiKeys6fba97b0);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bec0, 8);
		break;
	case 26:
		UICmdTblRegisterKeyHandlers(2, 1);
		UIInvLoadCubePicture();
		UISetPanelKeys(&sgtUiKeys6fba97d8);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bf48, 7);
		break;
	case 24:
		UITextCreateMessageLog();
		break;
	case 31:
		UISetPanelKeys(&sgtUiKeys6fba9918);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c188, 2);
		break;
	case 33:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010c1a0, 5);
		break;
	case 34:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010c1e0, 2);
		break;
	case 35:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers6fba9998, 3);
		break;
	case 36:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers6fba99c0, 3);
		break;
	case 37:
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers6fba99e8, 2);
		break;
	}
}

/* 1.07 0x6fb5ccf0: one key of a panel's table from the key bindings, else the default key (name ours). The last key is tested in the caller as well (1.07 tests
   index 7 before its call). FIT: inline size: the braces round the first `return` and the nested tests; it must count 126 - 142, so that the eighth call alone stays */
static void __fastcall UISetPanelKey(int nIndex, int nCmd, BOOL fPrimary, const UIKEYREC *ptKeys, WORD wDefault)
{
	WORD wKey;

	if (nIndex == -1)
	{
		return;
	}
	if (UICmdTblHasKey(nCmd, fPrimary) != FALSE)
	{
		wKey = UICmdTblFindKey(nCmd, fPrimary);
		if (wKey != 65535)
		{
			if (wKey <= 223)
			{
				ptKeys->ptTable[nIndex].dwId = wKey;
				return;
			}
		}
	}
	ptKeys->ptTable[nIndex].dwId = wDefault;
}

static void __fastcall UISetPanelKeys(const UIKEYREC *ptKeys)
{
	UISetPanelKey(ptKeys->anIndex[1], 22, TRUE, ptKeys, 192);
	UISetPanelKey(ptKeys->anIndex[0], 38, TRUE, ptKeys, VK_ESCAPE);
	UISetPanelKey(ptKeys->anIndex[4], 41, TRUE, ptKeys, 78);
	if (FogIsExpansion() != FALSE)
		UISetPanelKey(ptKeys->anIndex[6], 44, TRUE, ptKeys, 87);
	UISetPanelKey(ptKeys->anIndex[3], 22, FALSE, ptKeys, 192);
	UISetPanelKey(ptKeys->anIndex[2], 38, FALSE, ptKeys, VK_ESCAPE);
	UISetPanelKey(ptKeys->anIndex[5], 41, FALSE, ptKeys, 78);
	if (FogIsExpansion() != FALSE && ptKeys->anIndex[7] != -1)
		UISetPanelKey(ptKeys->anIndex[7], 44, FALSE, ptKeys, 87);
}

void __fastcall UIShutdownPanel(DWORD nUIId)
{
	switch (nUIId)
	{
	case 10:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
		sgfUi101436e0 = FALSE;
		break;
	case 0:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010b9f8, 4);
		break;
	case 3:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010baf8, 1);
		break;
	case 4:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bae0, 2);
		UISetOpenDelay();
		UISkillstreeReleaseButtons();
		break;
	case 2:
		UIDestroyNumberBox();
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb08, 2);
		UISetOpenDelay();
		break;
	case 1:
		UIDestroyNumberBox();
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010ba28, 4);
		UISetOpenDelay();
		break;
	case 5:
		ChatUnregister();
		ChatOnClose();
		if (sganUiState[12] == 0 && sganUiState[23] == 0 && sganUiState[25] == 0 && sganUiState[26] == 0 && sganUiState[27] == 0 && sganUiState[28] == 0 && sganUiState[29] == 0 && sganUiState[30] == 0 && sganUiState[32] == 0)
			UICmdTblRegisterKeyHandlers(1, 1);
		if (sganUiState[10] != 0)
			WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
		break;
	case 6:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb50, 2);
		break;
	case 19:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb68, 1);
		break;
	case 7:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb78, 2);
		break;
	case 8:
	case 14:
		UISetOpenDelay();
		UINPCMenuStopInteraction();
		break;
	case 9:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bb90, 7);
		SelectClear();
		break;
	case 11:
		if (GameHasWheel() != FALSE || GameHasMsWheel() != FALSE)
			WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bca0, 1);
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bbe8, 13);
		CmdOnPanelOpenClose(0);
		break;
	case 12:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010ba58, 8);
		UINPCMenuStopInteraction();
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 15:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd20, 7);
		UIQuestLogOnPanelClosed();
		UISetOpenDelay();
		break;
	case 17:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcf0, 4);
		UIQuestLogOnButtonPanelClosed();
		break;
	case 16:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bd78, 2);
		UITextOnScrollPanelClosed();
		UISetOpenDelay();
		break;
	case 18:
		UISetOpenDelay();
		break;
	case 20:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bd90, 5);
		WpSendClose();
		UISetOpenDelay();
		break;
	case 21:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010be00, 2);
		break;
	case 22:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010be18, 2);
		UIPartyFreeRows();
		UISetOpenDelay();
		break;
	case 23:
		if (UITradeUpdateGiveUpTimeout() != FALSE)
			break;
		ScrollSetSplit(0);
		UIDestroyNumberBox();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010be30, 13);
		UISetOpenDelay();
		UITradeCancelPanelClosed(0);
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 25:
		UIDestroyNumberBox();
		ScrollSetSplit(0);
		UIInvCloseBank();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bec0, 8);
		UISetOpenDelay();
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 26:
		ScrollSetSplit(0);
		UIInvCloseCube();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bf48, 7);
		UISetOpenDelay();
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 24:
		UITextDestroyMessageLog();
		break;
	case 31:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c188, 2);
		break;
	case 33:
		HelpCloseMenu();
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010c1a0, 5);
		break;
	case 34:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010c1e0, 2);
		break;
	case 35:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers6fba9998, 3);
		break;
	case 36:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers6fba99c0, 3);
		UIInvClearDescAndSelection();
		break;
	case 37:
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers6fba99e8, 2);
		break;
	}
}

DWORD __fastcall UIGetState(DWORD nUIId)
{
#line 3097
	D2ASSERT(nUIId < NUM_UI);
	return sganUiState[nUIId];
}

/* STAND-IN: dead function: without a caller in 1.14d; the lines 3097 - 4988 around it are the same in 1.10 */
BOOL __fastcall UITestDialogOpen(void)
{
	return UIDialogGetCount() != 0;
}

static inline BOOL UIStateAllowed(DWORD nUIId, DWORD nUIState)
{
	UNIT *ptPlayer;
	DWORD dwNpc;
	int i;

#line 4988
	D2ASSERT(sgNumStateTbl == NUM_UI);
	if (nUIState != 0 && (nUIState != UI_TOGGLE || sganUiState[nUIId] != 0))
		return TRUE;
	if (nUIId == 5 || nUIId == 9)
	{
		if (UIDialogGetCount() != FALSE && nUIId == 5 && sganUiState[24] == 0)
			return FALSE;
		if (sgdwUiTick > GetTickCount())
			return FALSE;
		if (nUIId == 9)
		{
			ptPlayer = UnitGetPlayer();
			if (!ptPlayer)
				return FALSE;
			if (ptPlayer->eType == UNIT_PLAYER && ptPlayer->dwMode == 17)
			{
				UnitSetAlive(ptPlayer);
				MsgSendCommand(65);
				if (ClientTestHardcore() == 0)
					return FALSE;
				MsgSendEndGameAndLeave();
				sgfInGame = FALSE;
				sgfServerSessionOpen = FALSE;
				ClientSetCharacterDied();
				ClientSetExitOnReturn(FALSE);
				GameSetLeave();
				return FALSE;
			}
		}
	}
	if (UITextIsScrollUp() != FALSE && nUIId != 10 && nUIId != 19 && nUIId != 17 && nUIId != 6 && nUIId != 7)
		return FALSE;
	for (i = 0; i < sgNumStateTbl; i++)
	{
		if (sganUiState[i] != 1)
			continue;
		switch (sgapnStateTbl[i][nUIId])
		{
		case 0:
			break;
		case 4:
			if (UINPCMenuGetActiveId(&dwNpc) != 0)
				UINPCMenuEndInteractionForId(dwNpc);
			break;
		case 1:
			UIChangeState(i, 1, 0);
			break;
		case 2:
			return FALSE;
		default:
#line 5067
			D2ASSERT(nUIId != UI_STATE_SHARE);
			ErrorManagerLog(" requested %d but %d says it's an error in ui.cpp\n", nUIId, i);
			return FALSE;
		}
	}
	return TRUE;
}

DWORD __fastcall UIChangeState(DWORD nUIId, DWORD nUIState, BOOL fMoveCursor)
{
	DWORD dwOld;
	DWORD dwNew;
	UNIT *ptPlayer;
	int nX;
	int nY;

#line 5086
	D2ASSERT(nUIId < NUM_UI);
	D2ASSERT(nUIState <= UI_TOGGLE);
	dwOld = sganUiState[nUIId];
	if ((FogIsExpansion() == FALSE || GameIsExpansion() == FALSE) && (nUIId == 35 || nUIId == 36 || nUIId == 37))
		return 0;
	if (UIStateAllowed(nUIId, nUIState) == FALSE)
		return 0;
	ptPlayer = UnitGetPlayer();
	switch (nUIState)
	{
	case UI_TOGGLE:
		if (ptPlayer)
		{
			if (UnitGetType(ptPlayer) == UNIT_PLAYER && UnitIsDead(ptPlayer) == FALSE)
				sganUiState[nUIId] = !sganUiState[nUIId];
			else if (nUIId == 5)
				sganUiState[5] = !sganUiState[5];
		}
		else
			sganUiState[nUIId] = !sganUiState[nUIId];
		break;
	case 1:
		sganUiState[nUIId] = 0;
		break;
	case 0:
		if (ptPlayer)
		{
			if (UnitGetType(ptPlayer) == UNIT_PLAYER && UnitIsDead(ptPlayer) == FALSE)
				sganUiState[nUIId] = 1;
		}
		else
			sganUiState[nUIId] = 1;
		break;
	}
	dwNew = sganUiState[nUIId];
	if (dwOld == 0)
	{
		if (dwNew != 0)
		{
			UIInitPanel(nUIId);
			if (nUIId == 5)
				ChatClearLine();
		}
	}
	else if (dwNew == 0)
		UIShutdownPanel(nUIId);
	nX = CursorGetX();
	nY = CursorGetY();
	switch (nUIId)
	{
	case 14:
		if (dwNew != 0)
			ScrollSetSplit(1);
		else
			ScrollSetSplit(0);
		break;
	case 12:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 32:
		if (dwNew != 0)
			ScrollSetSplit(3);
		else
			ScrollSetSplit(0);
		break;
	case 1:
		UIInvClearDescAndSelection();
	case 4:
		if (sganUiState[2] == 0 && sganUiState[20] == 0 && sganUiState[15] == 0 && sganUiState[16] == 0 && sganUiState[36] == 0 && sganUiState[37] == 0 && sganUiState[22] == 0)
		{
			if (dwNew != 0)
			{
				ScrollSetSplit(1);
				if (fMoveCursor != FALSE)
				{
					if (nX > gnScreenWidth / 4)
						CursorSetGameAreaPos(nX - gnScreenWidth / 4, nY);
				}
			}
			else
			{
				ScrollSetSplit(0);
				if (fMoveCursor != FALSE)
				{
					if (nX < gnScreenWidth / 2)
						CursorSetGameAreaPos(nX + gnScreenWidth / 4, nY);
				}
			}
		}
		else if (dwNew != 0)
			ScrollSetSplit(3);
		else
			ScrollSetSplit(2);
		break;
	case 2:
	case 15:
	case 16:
	case 20:
	case 22:
	case 36:
	case 37:
		if (sganUiState[1] == 0 && sganUiState[4] == 0)
		{
			if (dwNew != 0)
			{
				ScrollSetSplit(2);
				if (fMoveCursor != FALSE)
				{
					if (nX < gnScreenWidth - gnScreenWidth / 4)
						CursorSetGameAreaPos(nX + gnScreenWidth / 4, nY);
				}
			}
			else
			{
				ScrollSetSplit(0);
				if (fMoveCursor != FALSE)
				{
					if (nX > gnScreenWidth / 2)
						CursorSetGameAreaPos(nX - gnScreenWidth / 4, nY);
				}
			}
		}
		else if (dwNew != 0)
			ScrollSetSplit(3);
		else
			ScrollSetSplit(1);
		break;
	}
	return 1;
}

BOOL __fastcall UICloseOpenPanels(DWORD dwArg, BOOL fMoveCursor)
{
	int i;
	BOOL fResult;

	fResult = FALSE;
	for (i = 0; i < NUM_UI; i++)
	{
		if (sganUiState[i] == 1 && (sgafUiAutoClose[i] == 1 || (dwArg != 0 && i == 10)))
		{
			UIChangeState(i, 1, fMoveCursor);
			fResult = TRUE;
			if (i == 25 || i == 1)
				UIInvClearDescAndSelection();
		}
	}
	return fResult;
}

BOOL __fastcall UIGetStateUnchecked(DWORD dwUi)
{
	return sganUiState[dwUi];
}

HCELFILE __fastcall UIGetPentagramFile(void)
{
	return sghUiPentspin;
}

HCELFILE __fastcall UIGetFocusFile(void)
{
	return sghUiFocus16;
}

void __fastcall UIClearOpenDelay(void)
{
	sgfUiOpenDelay = FALSE;
	sgdwUiTick = 0;
}

void __fastcall UIEnableOpenDelay(void)
{
	sgfUiOpenDelay = TRUE;
}

void __fastcall UISetOpenDelay(void)
{
	if (sgfUiOpenDelay != FALSE)
		sgdwUiTick = GetTickCount() + 100;
}

DWORD __fastcall UISendMouseMove(void)
{
	DWORD dwPlace;
	WORD wY;

	wY = (WORD)CursorGetY();
	dwPlace = wY << 16;
	dwPlace |= CursorGetX() & 65535;
	return SendMessageA(D2GfxWindowGetHandle(), WM_MOUSEMOVE, 0, dwPlace);
}

void __fastcall UIDrawRosterSortKey(void)
{
	char szNumber[12];

	UNIT *ptUnit;
	ROSTERINFO *ptRoster;
	int nNumber;

	if (EnvTestFlagsSecondBit() == 0)
		return;
	ptUnit = UnitGetPlayer();
	if (!ptUnit)
		return;
	ptRoster = RosterFindEntry(UnitGetId(ptUnit));
	if (!ptRoster)
		return;
	nNumber = RosterGetSortKey(ptRoster);
	Unicode wszNumber[12];

	wsprintfA(szNumber, "%d", nNumber);
	Unicode::win2Unicode(wszNumber, szNumber, 12);
	D2WinFontDrawText(wszNumber, 600, 25, 4, 0);
}

void __fastcall UIDrawRosterList(void)
{
	char szNumber[12];
	char szLevel[20];
	ROSTERINFO *ptRoster;
	const char *pszName;
	const Unicode *pwszLevel;
	int nLine;
	int nY;

	GfxDrawRect(120, 30, 400, 350, 0, 0);
	ptRoster = RosterGetNext(NULL);
	D2WinFontDrawText(StrGetStringByIndex(4004), 150, 55, 4, 0);
	nY = sgnUi1010d758 + sgnUi1010d758 + 30;
	if (!ptRoster)
		return;
	do
	{
		pszName = RosterGetName(ptRoster);
		Unicode wszName[16];

		Unicode::win2Unicode(wszName, pszName, 16);
		wszName[15].wUnit = 0;
		nLine = nY + 25;
		D2WinFontDrawText(wszName, 150, nLine, 0, 0);
		Unicode wszText[20];
		if (RosterGetSharedParty(ptRoster) == 65535)
			pwszLevel = StrGetStringByIndex(4015);
		else
		{
			Unicode wszLevel[3];

			wsprintfA(szLevel, "%d", RosterGetSharedParty(ptRoster));
			Unicode::win2Unicode(wszLevel, szLevel, 2);
			Unicode::strcpy(wszText, StrGetStringByIndex(4016));
			Unicode::strcat(wszText, wszLevel);
			wszText[19].wUnit = 0;
			pwszLevel = wszText;
		}
		D2WinFontDrawText(pwszLevel, 320, nLine, 0, 0);
		if (EnvTestFlagsSecondBit() != 0)
		{
			Unicode wszNumber[12];

			wsprintfA(szNumber, "%d", RosterGetSortKey(ptRoster));
			Unicode::win2Unicode(wszNumber, szNumber, 12);
			D2WinFontDrawText(wszNumber, 130, nLine, 4, 0);
		}
		ptRoster = RosterGetNext(ptRoster);
		nY = nY + sgnUi1010d758;
		if (nY > 325 - sgnUi1010d758)
			return;
	} while (ptRoster);
}

void __fastcall UIInitPanelFiles(void)
{
	UIPartyLoadCels();
	UICharInit();
	UISkillstreeLoadChart();
	UISpellselInit();
	UITradeSetStateNone();
	UIInvClearDescAndSelection();
	UIPanelClearBeltItem();
	UIInvStopCubeAnimation();
	UIQuestLogClearActSelections();
	PartySetIconsShown();
	UIAutomapResetOffset(1);
	UIRestartLoadAlwaysRun();
}

void __fastcall UIShutdownPanelFiles(void)
{
	UIPartyUnloadCels();
	UICharShutdown();
	UISkillstreeUnloadChart();
	UISpellselShutdown();
	UIQuestLogClearStateRows();
	UINPCMenuResetState();
	UITradeCancel();
	UITextFreeMessages();
	PartyResetColors();
	if (sghUiActTitlePic)
	{
		ArchiveFreeCel(sghUiActTitlePic);
		sghUiActTitlePic = NULL;
	}
	if (sghUiDiedHardcore)
	{
		ArchiveFreeCel(sghUiDiedHardcore);
		sghUiDiedHardcore = NULL;
	}
	if (sghUiDiedInst)
	{
		ArchiveFreeCel(sghUiDiedInst);
		sghUiDiedInst = NULL;
	}
	UIRestartSaveAlwaysRun();
	CursorSetHeldItem(NULL);
}

const Unicode * __fastcall UIGetLevelName(DWORD dwLevel)
{
	LEVELDATAREC *ptLevel;

	ptLevel = LvlTblsGetLevelData(dwLevel);
	if (ptLevel)
	{
		if (dwLevel == 8)
		{
			if (QuestsGetState(0, 1) != 0)
				return StrGetStringByIndex(5048);
			return StrGetStringByIndex(5047);
		}
		return ptLevel->wszLevelName;
	}
	return StrGetStringByIndex(5389);
}

void __fastcall UISendCursorItemBack(void)
{
	UNIT *ptItem;

	ptItem = CursorGetHeldItem();
	if (ptItem)
		MsgSendCommandTwoDwords(39, ptItem->dwId, ptItem->dwId);
}

static void __fastcall UIDestroyNumberBox(void)
{
	if (sgfUiNumberActive != FALSE)
	{
		UICmdTblRegisterKeyHandlers(1, 1);
		sgfUiNumberActive = FALSE;
	}
	if (sgpUiNumberBoxEditBox)
		sgdwUi10143838 = sgpUiNumberBoxEditBox->GetSelection();
	if (sgpUiAskDialog)
	{
		UIDialogDestroy(sgpUiAskDialog);
		sgpUiAskDialog = NULL;
	}
	if (sgpUiAskSpin)
	{
		delete sgpUiAskSpin;
		sgpUiAskSpin = NULL;
	}
	if (sgpUiNumberBoxEditBox)
	{
		delete sgpUiNumberBoxEditBox;
		sgpUiNumberBoxEditBox = NULL;
	}
	if (sgpUiAskButtonOk)
	{
		delete sgpUiAskButtonOk;
		sgpUiAskButtonOk = NULL;
	}
	if (sgpUiAskCancelBtn)
	{
		delete sgpUiAskCancelBtn;
		sgpUiAskCancelBtn = NULL;
	}
	switch (sgnUi101436cc)
	{
	case 0:
		UICharClearNumberBoxUp();
		return;
	case 1:
	case 2:
	case 3:
	case 4:
		UIInvCloseGoldPrompt();
		return;
	}
#line 5830
	ErrorManagerLog("not implemented dummy %s %d ", D2_THIS_FILE, __LINE__);
}

void __fastcall UICreateNumberBox(int nKind)
{

	DWORD dwLines;
	DWORD dwString;
	DWORD dwMax;
	UNIT *hCursorItem;
	DWORD dwValue;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	int i;

	if (!UnitGetPlayer())
	{
		UIDestroyNumberBox();
		return;
	}
	hCursorItem = INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory);
	dwMax = 0;
	if (hCursorItem)
	{
		UIDestroyNumberBox();
		return;
	}
	if (sgpUiAskDialog)
		return;
	if (sgfUiNumberActive == FALSE)
	{
		UICmdTblRegisterKeyHandlers(0, 1);
		sgfUiNumberActive = TRUE;
	}
	sgdwUi10143838 = 0;
	switch (nKind)
	{
	case 0:
		UICharSetNumberBoxUp();
		dwString = 4033;
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
		break;
	case 1:
		dwString = 4033;
		UIInvOpenGoldPrompt(1);
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
		break;
	case 2:
		dwString = 4046;
		UIInvOpenGoldPrompt(2);
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
		break;
	case 3:
		dwString = 4049;
		UIInvOpenGoldPrompt(3);
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
		break;
	case 4:
		dwString = 4050;
		UIInvOpenGoldPrompt(4);
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 15, 0);
		break;
	default:
		UIDestroyNumberBox();
		return;
	}
	sgnUi101436cc = nKind;
	sgpUiAskDialog = UIDialogCreateWithBackground(215, 140, UINumberBoxOnDialog, NULL, 0, 1);
	UIDialogSetHighlightMode(sgpUiAskDialog, 1);
	D2WinFontSet(1);
	Unicode wszText[256];

	for (i = 0; i < 256; i++)
		wszText[i] = 0;
	if (nKind == 5)
	{
		dwValue = StatsUnitGetValue(UnitGetPlayer(), 15, 0);
		dwValue += StatsUnitGetValue(UnitGetPlayer(), 14, 0);
		Unicode::sprintf(256, wszText, StrGetStringByIndex(dwString), dwValue);
	}
	else
		Unicode::strcpy(wszText, StrGetStringByIndex(dwString));
	ptLine = (TEXTLINE *)D2WinFontBreakText(wszText, (int *)&dwLines, 200);
	while (ptLine)
	{
		UIDialogAddLine(sgpUiAskDialog, ptLine->pwszText, 24, 0, 4, 1, 0, 0);
		ptNext = ptLine->ptNext;
#line 6148
		D2FREE2(ptLine->pwszText);
		D2FREE2(ptLine);
		ptLine = ptNext;
	}
	sgpUiAskSpin = new SpinnerWrapper(223, 219, 0, UINumberBoxOnSpin);
	UIDialogAddWidget(sgpUiAskDialog, sgpUiAskSpin, 0, 0);
	sgpUiNumberBoxEditBox = new EditBoxWrapper(258, 228, 100, 1, dwMax, 10, UINumberBoxOnEdit, 1);
	UIDialogAddWidget(sgpUiAskDialog, sgpUiNumberBoxEditBox, 0, 0);
	if (sgpUiNumberBoxEditBox)
		sgpUiNumberBoxEditBox->SetKeyRepeat(1);
	sgpUiAskButtonOk = new ButtonWrapper(250, 287, 0, UINumberBoxOnAccept);
	UIDialogAddWidget(sgpUiAskDialog, sgpUiAskButtonOk, 0, 0);
	sgpUiAskButtonOk->SetEnterKey(1);
	sgpUiAskCancelBtn = new ButtonWrapper(355, 287, 1, UINumberBoxOnCancel);
	UIDialogAddWidget(sgpUiAskDialog, sgpUiAskCancelBtn, 0, 0);
	if (nKind == 2)
		UITradeWithdrawAccept();
	else if (nKind == 3 || nKind == 7 || nKind == 6)
	{
		if (sgpUiNumberBoxEditBox)
			sgpUiNumberBoxEditBox->SetValue(dwMax);
	}
}

static BOOL __fastcall UINumberBoxOnDialog(void)
{
	UIDestroyNumberBox();
	return FALSE;
}

static BOOL __fastcall UINumberBoxOnEdit(void)
{
	return FALSE;
}

static BOOL __fastcall UINumberBoxOnSpin(void)
{
	DWORD dwAnswer;
	DWORD dwStep;
	DWORD dwValue;
	DWORD dwMax;

	dwAnswer = sgpUiAskSpin->GetSelection();
	dwStep = sgpUiAskSpin->GetStep(0);
	if (sgpUiNumberBoxEditBox)
		sgdwUi10143838 = sgpUiNumberBoxEditBox->GetSelection();
	dwValue = sgdwUi10143838;
	if (sgnUi101436cc == 4)
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 15, 0);
	else
		dwMax = StatsUnitGetValue(UnitGetPlayer(), 14, 0);
	if (dwAnswer == 1)
	{
		dwValue += dwStep;
		if (dwValue > dwMax)
			dwValue = dwMax;
	}
	else if (dwAnswer == 2)
	{
		if (dwStep > dwValue)
			dwValue = 0;
		else if (dwValue != 0)
			dwValue -= dwStep;
	}
	sgdwUi10143838 = dwValue;
	if (sgpUiNumberBoxEditBox)
		sgpUiNumberBoxEditBox->SetValue(dwValue);
	return FALSE;
}

static BOOL __fastcall UINumberBoxOnAccept(void)
{
	DWORD dwValue;
	DWORD dwKind;

	UIDestroyNumberBox();
	dwValue = sgdwUi10143838;
	dwKind = sgnUi101436cc;
	if (dwValue == 0)
	{
		if (dwKind == 2)
			UITradeChangeGoldOffer(0);
		return TRUE;
	}
	switch (dwKind)
	{
	case 0:
	case 1:
		MsgSendCommandTwoDwords(80, UnitGetId(UnitGetPlayer()), sgdwUi10143838);
		return TRUE;
	case 2:
		UITradeChangeGoldOffer(dwValue);
		SoundInstCreateOrReuse(221, NULL, 0, 0, 0);
		return TRUE;
	case 4:
		MsgSendCommandThreeWords(79, 19, (WORD)(dwValue >> 16), (WORD)dwValue);
		SoundInstCreateOrReuse(221, NULL, 0, 0, 0);
		return TRUE;
	case 3:
		MsgSendCommandThreeWords(79, 20, (WORD)(dwValue >> 16), (WORD)dwValue);
		SoundInstCreateOrReuse(221, NULL, 0, 0, 0);
		return TRUE;
	}
	return TRUE;
}

static BOOL __fastcall UINumberBoxOnCancel(void)
{
	UIDestroyNumberBox();
	return TRUE;
}

void __fastcall UIClearNumberBoxSlots(void)
{
	sgpUiAskDialog = NULL;
	sgpUiAskSpin = NULL;
	sgpUiNumberBoxEditBox = NULL;
	sgpUiAskCancelBtn = NULL;
	sgpUiAskButtonOk = NULL;
	sgfUiNumberActive = FALSE;
}

void __fastcall UICloseNumberBox(void)
{
	UIDestroyNumberBox();
}

void __fastcall UIDrawNumberBox(void)
{
	if (sgpUiAskDialog)
		UIDialogDraw(sgpUiAskDialog);
}

void __fastcall UIRegisterAutoMapHandlers(BOOL fRegister)
{
	if (fRegister != FALSE)
	{
		if (sganUiState[10] != 0)
			WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
		return;
	}
	if (sganUiState[10] != 0)
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
}

HCELFILE __fastcall UILoadBuySellFile(void)
{
	char szPath[MAX_PATH];

	if (!sghUiBuySell)
	{
		wsprintfA(szPath, "%s\\ui\\panel\\buysellbtn", "DATA\\GLOBAL");
		sghUiBuySell = ArchiveLoadCel(szPath, 0);
	}
	return sghUiBuySell;
}

void * __fastcall UIReadFileWhole(const char *pszName, DWORD *pdwSize)
{
	char szPath[260];
	HANDLE hFile;
	BYTE *pbData;
	DWORD dwRead;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(0));
	hFile = CreateFileA(pszName, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return NULL;
	*pdwSize = GetFileSize(hFile, NULL);
#line 6282
	pbData = (BYTE *)D2ALLOC2(*pdwSize);
	memset(pbData, 0, *pdwSize);
	ReadFile(hFile, pbData, *pdwSize, &dwRead, NULL);
	CloseHandle(hFile);
	return pbData;
}

void __stdcall UIAnswerMessage(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UISetLoadingPalette(void)
{
	char szPl2[MAX_PATH];
	char szDat[MAX_PATH];

	sprintf(szDat, "%s\\Palette\\Loading\\pal.dat", "DATA\\GLOBAL");
	sprintf(szPl2, "%s\\Palette\\Loading\\pal.pl2", "DATA\\GLOBAL");
	D2WinPaletteLoad(szDat, szPl2);
}

void __fastcall UIBeginLoadingScreen(void)
{
	char szName[MAX_PATH];

	UIEndLoadingScreen();
	UISetLoadingPalette();
	if (StrGetUseLanguage() != 0)
		sprintf(szName, "%s\\UI\\LoadingScreen", "DATA\\LOCAL");
	else
		sprintf(szName, "%s\\UI\\Loading\\Loadingscreen", "DATA\\GLOBAL");
	sghLoadScreenProgress = ArchiveLoadCel(szName, 0);
	sgnUi1014383c = 0;
	sgfUiLoading = TRUE;
	MsgSetProgress(0, 0);
	sgfUi10143438 = sgfActLeft;
}

void __fastcall UIDrawLoadingScreen(DWORD dwStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwType;
	int nFrames;
	int nWidth;

	if (D2GfxWindowUpdateMinimized() == FALSE)
		D2GfxScaleClearBackBuffer(0);
	dwType = GameGetGameType();
	GameUpdatePing();
	if (D2GfxWindowUpdateMinimized() == FALSE)
	{
		D2WinPaletteUpdate();
		if (D2GfxBeginFrame(TRUE, 0, 0, 0) == 0)
		{
			if (dwStep != 0)
				sgnUi1014383c++;
			return;
		}
		{
			if (!sghLoadScreenProgress)
				UIBeginLoadingScreen();
#line 6559
			D2ASSERT(sghLoadScreenProgress);
			if (dwType == 6 || dwType == 8 || dwType == 7 || dwType == 9)
			{
				if (sgabUiLoadColor[0] == 0)
				{
					sgabUiLoadColor[0] = D2WinPaletteGetColor(96, 0, 0);
					sgabUiLoadColor[1] = D2WinPaletteGetColor(255, 255, 0);
				}
				if (sgfUi10143438 == FALSE)
				{
					D2GfxScaleFillSpan(gnScreenWidth / 2 - 130, gnScreenHeight / 2 + 158, gnScreenWidth / 2 + 130, gnScreenHeight / 2 + 178, sgabUiLoadColor[1], 1);
					D2GfxScaleFillSpan(gnScreenWidth / 2 - 128, gnScreenHeight / 2 + 160, gnScreenWidth / 2 + 128, gnScreenHeight / 2 + 176, 0, 5);
					nWidth = MsgGetProgress();
					if (nWidth != 0)
						GfxDrawRect(gnScreenWidth / 2 - 128, gnScreenHeight / 2 + 160, nWidth, 16, sgabUiLoadColor[0], 5);
				}
			}
			nFrames = D2CMPCelFileGetNumFrames(sghLoadScreenProgress);
			if (sgnUi1014383c >= nFrames)
				sgnUi1014383c = nFrames - 1;
			tCelContext.hCelFile = sghLoadScreenProgress;
			tCelContext.dwDirection = 0;
			tCelContext.dwFrame = sgnUi1014383c;
			D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 128, gnScreenHeight / 2 + 128, -1, 5, 0);
			D2GfxEndFrameAndPresent();
			GameButtonsRelease();
			GameButtonsClear();
		}
	}
	if (dwStep != 0)
		sgnUi1014383c++;
}

void __fastcall UISetLoadingAct(DWORD dwAct)
{
	sgdwUi10143710 = dwAct;
}

DWORD __fastcall UIGetLoadingAct(void)
{
	return sgdwUi10143710;
}

void __fastcall UIEndLoadingScreen(void)
{
	if (sghLoadScreenProgress)
	{
		ArchiveFreeCel(sghLoadScreenProgress);
		sghLoadScreenProgress = NULL;
		D2WinPaletteSetAct(sgdwUi10143710);
		D2CMPPalShiftSetLevel(sgdwUi10143710);
		UIAutomapSetColors();
		UIInvInitColors();
		UIPartySetHintFrameColorRed();
		UIPartySetHintFrameColorBlack();
		UISkillstreeSetTabColor();
		UIPanelInitColorRed();
		UIPanelInitColorGold();
		UIPanelInitBeltBoxColors();
		UIPanelInitColorBlue();
		EnvLoadLevel(sgdwInitLevel);
		GameExtendLatenessGrace(2000);
	}
	sgdwUi10143708 = 0;
	sghLoadScreenProgress = NULL;
	sgfUiLoading = FALSE;
}

DWORD __fastcall UIIsLoading(void)
{
	return sgfUiLoading;
}

BOOL __fastcall UITestAnimTickDue(void)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (dwTick - sgdwUi10143844 > 50)
	{
		sgdwUi10143844 = dwTick;
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall UIGetFreeScreenRect(RECT *ptRect)
{
	ptRect->left = 0;
	ptRect->right = gnScreenWidth;
	ptRect->top = 0;
	ptRect->bottom = gnScreenWidth;
	if (sganUiState[23] != 0 || sganUiState[25] != 0 || sganUiState[26] != 0 || sganUiState[12] != 0 || sganUiState[28] != 0 || sganUiState[27] != 0)
		return FALSE;
	if (sganUiState[29] != 0 || sganUiState[22] != 0 || sganUiState[2] != 0 || sganUiState[15] != 0 || sganUiState[36] != 0 || sganUiState[37] != 0 || sganUiState[20] != 0)
		ptRect->left = gnScreenWidth / 2;
	if (sganUiState[1] != 0 || sganUiState[4] != 0)
		ptRect->right = gnScreenWidth / 2;
	return ptRect->left != ptRect->right;
}

int __fastcall UIGetWorldClickLimitY(void)
{
	return gnScreenHeight - 49;
}

void __fastcall UIRegisterCmdHandlers(void)
{
	WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bbe8, 13);
	if (GameHasWheel() != FALSE || GameHasMsWheel() != FALSE)
		WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bca0, 1);
}

void __fastcall UIOnResolutionChange(DWORD dwMode)
{
	UITextReopenMessageLog();
	UINPCMenuReopenAfterHireList();
}

BOOL __fastcall UIIsNumberBoxOpen(void)
{
	return sgpUiAskDialog != NULL;
}
