#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\Restart.cpp"
#include "D2Client.h"
#include "D2Macros.h"

#define MAX_CHOICE			4

struct RESTARTUIREC
{
 	DWORD		dwCloseOnMenu;
 	DWORD		dwRestore;
 	DWORD		dwWasOpen;
};

struct RESTARTMENUINFO
{
 	int			nNumItems;
 	int			nItemHeight;
 	int			nButtonY;
 	int			nPentagramY;
 	int			nSliderY;
 	int			field_14;
};

struct RESTARTMENUITEM;
typedef BOOL (__cdecl *PFNRESTARTENABLED)(void);
typedef void (__fastcall *PFNRESTARTITEM)(struct RESTARTMENUITEM *ptItem, DWORD dwArg);

struct RESTARTMENUITEM
{
 	int			nType;
 	BOOL		fExpansion;
 	int			nY;
 	char		pcButtonFile[MAX_PATH];
 	PFNRESTARTENABLED	pfnEnabled;
 	PFNRESTARTITEM		pfnOnChoose;
 	PFNRESTARTITEM		pfnLoad;
 	PFNRESTARTITEM		pfnRefresh;
 	DWORD		dwCount;
 	DWORD		nValue;
 	DWORD		field_120;
 	char		pcChoiceFile[MAX_CHOICE][MAX_PATH];
 	HCELFILE	hButtonCelFile;
 	HCELFILE	ahChoiceCelFiles[MAX_CHOICE];
};

typedef float RESTARTX87;

static struct
{
	RESTARTUIREC at100ff698[NUM_UI];
} sgtRestartUiBlock =
{
	{
		{ 0 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1, 1 },
		{ 1, 1 },
		{ 1 },
		{ 0 },
		{ 1, 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1, 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1, 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1 },
		{ 1, 1 }, { 1 }, { 1 },
	},
};
typedef RESTARTUIREC T_sgatRestartUiRecs[NUM_UI];
#define sgatRestartUiRecs (*(T_sgatRestartUiRecs *)((BYTE *)&sgtRestartUiBlock + 0))
static struct
{
	int an101400a0[8];
	int an101400c0[8];
	DWORD adw101400e0[8];
	DWORD adw10140100[8];
	DWORD adw10140120[8];
	int nMenuSel10140140;
	RESTARTMENUINFO *ptMenuInfo;
	RESTARTMENUITEM *ptMenuItem;
	int n1014014c;
	DWORD dwMenuButtonDown;
	DWORD dwSliderHeld;
	HCELFILE h10140158;
	HCELFILE h1014015c;
	HCELFILE h10140160;
	int nPentagramLeftX;
	int n1014016c;
	int nMenuCursorY;
	HCELFILE h10140174;
	HCELFILE h10140178;
	DWORD dw1014017c;
	DWORD dwMiniPanelShiftRight;
	DWORD dwMiniPanelCovered;
	DWORD dw10140188;
} sgtRestartBlock;
typedef int T_sganMiniButtonX[8];
#define sganMiniButtonX (*(T_sganMiniButtonX *)((BYTE *)&sgtRestartBlock + 0))
typedef int T_sganMiniButtonY[8];
#define sganMiniButtonY (*(T_sganMiniButtonY *)((BYTE *)&sgtRestartBlock + 32))
typedef DWORD T_sgadwMiniButtonKinds[8];
#define sgadwMiniButtonKinds (*(T_sgadwMiniButtonKinds *)((BYTE *)&sgtRestartBlock + 64))
typedef DWORD T_sgadwMiniButtonsHeld[8];
#define sgadwMiniButtonsHeld (*(T_sgadwMiniButtonsHeld *)((BYTE *)&sgtRestartBlock + 96))
typedef DWORD T_sgadwMiniButtonFrames[8];
#define sgadwMiniButtonFrames (*(T_sgadwMiniButtonFrames *)((BYTE *)&sgtRestartBlock + 128))
typedef int T_sgnMenuSel10140140;
#define sgnMenuSel10140140 (*(T_sgnMenuSel10140140 *)((BYTE *)&sgtRestartBlock + 160))
typedef RESTARTMENUINFO *T_sgptMenuInfo;
#define sgptMenuInfo (*(T_sgptMenuInfo *)((BYTE *)&sgtRestartBlock + 164))
typedef RESTARTMENUITEM *T_sgptMenuItem;
#define sgptMenuItem (*(T_sgptMenuItem *)((BYTE *)&sgtRestartBlock + 168))
typedef int T_sgnPentagramFrame;
#define sgnPentagramFrame (*(T_sgnPentagramFrame *)((BYTE *)&sgtRestartBlock + 172))
typedef DWORD T_sgdwMenuButtonDown;
#define sgdwMenuButtonDown (*(T_sgdwMenuButtonDown *)((BYTE *)&sgtRestartBlock + 176))
typedef DWORD T_sgdwSliderHeld;
#define sgdwSliderHeld (*(T_sgdwSliderHeld *)((BYTE *)&sgtRestartBlock + 180))
typedef HCELFILE T_sghOptBar;
#define sghOptBar (*(T_sghOptBar *)((BYTE *)&sgtRestartBlock + 184))
typedef HCELFILE T_sghOptBarC;
#define sghOptBarC (*(T_sghOptBarC *)((BYTE *)&sgtRestartBlock + 188))
typedef HCELFILE T_sghOptSkull;
#define sghOptSkull (*(T_sghOptSkull *)((BYTE *)&sgtRestartBlock + 192))
typedef int T_sgnPentagramWidth;
#define sgnPentagramWidth (*(T_sgnPentagramWidth *)((BYTE *)&sgtRestartBlock + 196))

typedef int T_sgnMenuCursorX;
#define sgnMenuCursorX (*(T_sgnMenuCursorX *)((BYTE *)&sgtRestartBlock + 200))
typedef int T_sgnMenuCursorY;
#define sgnMenuCursorY (*(T_sgnMenuCursorY *)((BYTE *)&sgtRestartBlock + 204))
typedef HCELFILE T_sghMiniPanel;
#define sghMiniPanel (*(T_sghMiniPanel *)((BYTE *)&sgtRestartBlock + 208))
typedef HCELFILE T_sghMiniPanelBtn;
#define sghMiniPanelBtn (*(T_sghMiniPanelBtn *)((BYTE *)&sgtRestartBlock + 212))
typedef DWORD T_sgdwMiniPanelShiftLeft;
#define sgdwMiniPanelShiftLeft (*(T_sgdwMiniPanelShiftLeft *)((BYTE *)&sgtRestartBlock + 216))
typedef DWORD T_sgdwMiniPanelShiftRight;
#define sgdwMiniPanelShiftRight (*(T_sgdwMiniPanelShiftRight *)((BYTE *)&sgtRestartBlock + 220))
typedef DWORD T_sgdwMiniPanelCovered;
#define sgdwMiniPanelCovered (*(T_sgdwMiniPanelCovered *)((BYTE *)&sgtRestartBlock + 224))
typedef DWORD T_sgdw10140188;
#define sgdw10140188 (*(T_sgdw10140188 *)((BYTE *)&sgtRestartBlock + 228))
static DWORD sgdwMiniPanelSingle = 0;
static DWORD sgdwMiniButtonDown = 0;

static void __fastcall UIRestartSelectOrDragAt(int nX, int nY);
static __inline void __fastcall UIRestartDrawSlider(RESTARTMENUITEM *ptItem, int nItemY, DWORD dwMode, BOOL fCompact);
static void __fastcall UIRestartChooseSelected(_PARAMS *ptMsg);
static int __fastcall UIRestartFindItemAt(int nY);
static void __fastcall UIRestartDrawMiniPanelPic(DWORD dwState);
static void __fastcall UIRestartDrawMiniButton(DWORD dwFrame, int nX, int nY, DWORD dwUnused);
static void __fastcall UIRestartSetMiniButtons(DWORD dwState);
static void __fastcall UIRestartDrawMiniButtons(DWORD dwState);
static void __fastcall UIRestartDrawMiniHint(DWORD dwState);
static void __fastcall UIRestartPressMiniButton(DWORD dwKind, int nIndex);

static BOOL __cdecl UIRestartCanSoundOptions(void);
static BOOL __cdecl UIRestartCanSound(void);
static BOOL __cdecl UIRestartCanMusic(void);
static BOOL __cdecl UIRestartCan3DSound(void);
static void __fastcall UIRestartOn3DSound(RESTARTMENUITEM *ptItem, DWORD dwArg);
static BOOL __cdecl UIRestartCan3DBias(void);
static BOOL __cdecl UIRestartCanEAX(void);
static void __fastcall UIRestartOnEAX(RESTARTMENUITEM *ptItem, DWORD dwArg);
static BOOL __cdecl UIRestartCanNPCSpeech(void);
static BOOL __cdecl UIRestartCanPerspective(void);
static BOOL __cdecl UIRestartCanGamma(void);
static BOOL __cdecl UIRestartCanAutoMapPartyNames(void);
static void __fastcall UIRestartOnOptions(void);
static void __fastcall UIRestartOnExit(DWORD dwMenuItem, HWND *phWnd);
static void __fastcall UIRestartOnReturnToGame(void);
static void __fastcall UIRestartOnSoundOptions(void);
static void __fastcall UIRestartOnVideoOptions(void);
static void __fastcall UIRestartOnAutoMapOptions(void);
static void __fastcall UIRestartOnCfgOptions(void);
static void __fastcall UIRestartOnPrevious(void);
static void __fastcall UIRestartOnSound(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetSoundStep(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnMusic(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetMusicStep(RESTARTMENUITEM *ptItem);
BOOL __fastcall SoundChanIs3D(void);
BOOL __fastcall SoundChanToggle3D(void);
static void __fastcall UIRestartSet3DSound(RESTARTMENUITEM *ptItem);
BOOL __fastcall SoundChanIsEaxWanted(void);
BOOL __fastcall SoundChanToggleEax(void);
static void __fastcall UIRestartSetEAX(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnPositionalBias(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetPositionalBiasStep(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnNPCSpeech(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartLoadNPCSpeech(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnSPrevious(void);
static void __fastcall UIRestartOnLightQuality(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartLoadLightQuality(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnBlendShadow(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartLoadBlendShadow(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnPerspective(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartLoadPerspective(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnGamma(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartLoadGamma(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnContrast(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartLoadContrast(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnResolution(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetResolution(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnAutoMapMode(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetAutoMapMode(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnAutoMapFade(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetAutoMapFade(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnAutoMapCenter(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetAutoMapCenter(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnAutoMapParty(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetAutoMapParty(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartOnAutoMapPartyNames(RESTARTMENUITEM *ptItem);
static void __fastcall UIRestartSetAutoMapPartyNames(RESTARTMENUITEM *ptItem);

static struct
{
	RESTARTMENUINFO atMenuInfo100ff840[1];
	RESTARTMENUITEM atMenuItem100ff858[3];
	RESTARTMENUINFO atMenuInfo10100518[1];
	RESTARTMENUITEM atMenuItem10100530[5];
	RESTARTMENUINFO atMenuInfo10101a70[1];
	RESTARTMENUITEM atMenuItem10101a88[8];
	RESTARTMENUINFO atMenuInfo10103c88[1];
	RESTARTMENUITEM atMenuItem10103ca0[7];
	RESTARTMENUINFO atMenuInfoVideoEx[1];
	RESTARTMENUITEM atMenuItemVideoEx[8];
	RESTARTMENUINFO atMenuInfo10105620[1];
	RESTARTMENUITEM atMenuItem10105638[6];
	RESTARTMENUINFO atMenuInfoAutoMapEx[1];
	RESTARTMENUITEM atMenuItemAutoMapEx[7];
} sgtRestartMenus =
{
	{
		{ 3, 50, 39, 51, 0, 0 },
	},
	{
		{
			0,
			0,
			0,
			"Options",
			NULL,
			(PFNRESTARTITEM)UIRestartOnOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"Exit",
			NULL,
			(PFNRESTARTITEM)UIRestartOnExit,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"ReturnToGame",
			NULL,
			(PFNRESTARTITEM)UIRestartOnReturnToGame,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 5, 50, 39, 51, 0, 0 },
	},
	{
		{
			0,
			0,
			0,
			"SoundOptions",
			UIRestartCanSoundOptions,
			(PFNRESTARTITEM)UIRestartOnSoundOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"VideoOptions",
			NULL,
			(PFNRESTARTITEM)UIRestartOnVideoOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"AutoMapOptions",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"CfgOptions",
			NULL,
			(PFNRESTARTITEM)UIRestartOnCfgOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"Previous",
			NULL,
			(PFNRESTARTITEM)UIRestartOnPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 8, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"SoundOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Sound",
			UIRestartCanSound,
			(PFNRESTARTITEM)UIRestartOnSound,
			(PFNRESTARTITEM)UIRestartSetSoundStep,
			NULL,
			21,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Music",
			UIRestartCanMusic,
			(PFNRESTARTITEM)UIRestartOnMusic,
			(PFNRESTARTITEM)UIRestartSetMusicStep,
			NULL,
			21,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"3DSound",
			UIRestartCan3DSound,
			(PFNRESTARTITEM)UIRestartOn3DSound,
			(PFNRESTARTITEM)UIRestartSet3DSound,
			(PFNRESTARTITEM)UIRestartSet3DSound,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"EAX",
			UIRestartCanEAX,
			(PFNRESTARTITEM)UIRestartOnEAX,
			(PFNRESTARTITEM)UIRestartSetEAX,
			(PFNRESTARTITEM)UIRestartSetEAX,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"3DBias",
			UIRestartCan3DBias,
			(PFNRESTARTITEM)UIRestartOnPositionalBias,
			(PFNRESTARTITEM)UIRestartSetPositionalBiasStep,
			NULL,
			21,
			0,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"NPCSpeech",
			UIRestartCanNPCSpeech,
			(PFNRESTARTITEM)UIRestartOnNPCSpeech,
			(PFNRESTARTITEM)UIRestartLoadNPCSpeech,
			NULL,
			3,
			2,
			0,
			{ "AudioOnly", "TextOnly", "AudioText", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			(PFNRESTARTITEM)UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 7, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"VideoOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"LightQuality",
			NULL,
			(PFNRESTARTITEM)UIRestartOnLightQuality,
			(PFNRESTARTITEM)UIRestartLoadLightQuality,
			NULL,
			3,
			2,
			0,
			{ "Low", "Medium", "High", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"BlendShadow",
			NULL,
			(PFNRESTARTITEM)UIRestartOnBlendShadow,
			(PFNRESTARTITEM)UIRestartLoadBlendShadow,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"Perspective",
			UIRestartCanPerspective,
			(PFNRESTARTITEM)UIRestartOnPerspective,
			(PFNRESTARTITEM)UIRestartLoadPerspective,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Gamma",
			UIRestartCanGamma,
			(PFNRESTARTITEM)UIRestartOnGamma,
			(PFNRESTARTITEM)UIRestartLoadGamma,
			NULL,
			21,
			0,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Contrast",
			NULL,
			(PFNRESTARTITEM)UIRestartOnContrast,
			(PFNRESTARTITEM)UIRestartLoadContrast,
			NULL,
			100,
			50,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			(PFNRESTARTITEM)UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 8, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"VideoOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			1,
			0,
			"Resolution",
			NULL,
			(PFNRESTARTITEM)UIRestartOnResolution,
			(PFNRESTARTITEM)UIRestartSetResolution,
			NULL,
			2,
			0,
			0,
			{ "640x480", "800x600", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"LightQuality",
			NULL,
			(PFNRESTARTITEM)UIRestartOnLightQuality,
			(PFNRESTARTITEM)UIRestartLoadLightQuality,
			NULL,
			3,
			2,
			0,
			{ "Low", "Medium", "High", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"BlendShadow",
			NULL,
			(PFNRESTARTITEM)UIRestartOnBlendShadow,
			(PFNRESTARTITEM)UIRestartLoadBlendShadow,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"Perspective",
			UIRestartCanPerspective,
			(PFNRESTARTITEM)UIRestartOnPerspective,
			(PFNRESTARTITEM)UIRestartLoadPerspective,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Gamma",
			UIRestartCanGamma,
			(PFNRESTARTITEM)UIRestartOnGamma,
			(PFNRESTARTITEM)UIRestartLoadGamma,
			NULL,
			21,
			0,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Contrast",
			NULL,
			(PFNRESTARTITEM)UIRestartOnContrast,
			(PFNRESTARTITEM)UIRestartLoadContrast,
			NULL,
			100,
			50,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			(PFNRESTARTITEM)UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 6, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"AutoMapOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapFade",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapFade,
			(PFNRESTARTITEM)UIRestartSetAutoMapFade,
			(PFNRESTARTITEM)UIRestartSetAutoMapFade,
			4,
			0,
			0,
			{ "SmallNo", "Center", "Everything", "Auto" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapCenter",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapCenter,
			(PFNRESTARTITEM)UIRestartSetAutoMapCenter,
			(PFNRESTARTITEM)UIRestartSetAutoMapCenter,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapParty",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapParty,
			(PFNRESTARTITEM)UIRestartSetAutoMapParty,
			(PFNRESTARTITEM)UIRestartSetAutoMapParty,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapPartyNames",
			UIRestartCanAutoMapPartyNames,
			(PFNRESTARTITEM)UIRestartOnAutoMapPartyNames,
			(PFNRESTARTITEM)UIRestartSetAutoMapPartyNames,
			(PFNRESTARTITEM)UIRestartSetAutoMapPartyNames,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			(PFNRESTARTITEM)UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 7, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"AutoMapOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			1,
			0,
			"AutoMapMode",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapMode,
			(PFNRESTARTITEM)UIRestartSetAutoMapMode,
			NULL,
			2,
			0,
			0,
			{ "Full", "Mini", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapFade",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapFade,
			(PFNRESTARTITEM)UIRestartSetAutoMapFade,
			(PFNRESTARTITEM)UIRestartSetAutoMapFade,
			4,
			0,
			0,
			{ "SmallNo", "Center", "Everything", "Auto" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapCenter",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapCenter,
			(PFNRESTARTITEM)UIRestartSetAutoMapCenter,
			(PFNRESTARTITEM)UIRestartSetAutoMapCenter,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapParty",
			NULL,
			(PFNRESTARTITEM)UIRestartOnAutoMapParty,
			(PFNRESTARTITEM)UIRestartSetAutoMapParty,
			(PFNRESTARTITEM)UIRestartSetAutoMapParty,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapPartyNames",
			UIRestartCanAutoMapPartyNames,
			(PFNRESTARTITEM)UIRestartOnAutoMapPartyNames,
			(PFNRESTARTITEM)UIRestartSetAutoMapPartyNames,
			(PFNRESTARTITEM)UIRestartSetAutoMapPartyNames,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			(PFNRESTARTITEM)UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
};

static void __fastcall UIRestartOnOptions(void)
{
	UIRestartOpenMenu(0, 1);
}

static void __fastcall UIRestartOnExit(DWORD dwMenuItem, HWND *phWnd)
{
	DWORD i;

	ClientSetExitOnReturn(FALSE);
	SendMessageA(*phWnd, WM_CLOSE, 0, 0);
	GameSetLeaveSent(TRUE);
	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	for (i = 0; i < NUM_UI; i++)
	{
		if (sgatRestartUiRecs[i].dwWasOpen)
			UIChangeState(i, 0, 0);
	}
}

static void __fastcall UIRestartOnReturnToGame(void)
{
	DWORD i;

	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	for (i = 0; i < NUM_UI; i++)
	{
		if (sgatRestartUiRecs[i].dwWasOpen)
			UIChangeState(i, 0, 0);
	}
}

#line 949
static void __fastcall UIRestartOnSoundOptions(void)
{
	UIRestartOpenMenu(0, 2);
}

static void __fastcall UIRestartOnVideoOptions(void)
{
	UIRestartOpenMenu(0, 3);
}

static void __fastcall UIRestartOnAutoMapOptions(void)
{
	UIRestartOpenMenu(0, 4);
}

static void __fastcall UIRestartOnCfgOptions(void)
{
	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	UIChangeState(11, 0, 0);
}

#line 976
static void __fastcall UIRestartOnSound(RESTARTMENUITEM *ptItem)
{
	D2SoundSetMasterVolume((int)(__int64)(100.0f / (float)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
}

static void __fastcall UIRestartSetSoundStep(RESTARTMENUITEM *ptItem)
{
	DWORD nVolume;

	nVolume = (int)D2SoundGetMasterVolume();
	ptItem->nValue = (int)(__int64)((float)(__int64)(DWORD)(ptItem->dwCount - 1) * (nVolume + 1) * 0.01f);
}

#line 994
static void __fastcall UIRestartOnMusic(RESTARTMENUITEM *ptItem)
{
	D2SoundSetMusicVolume((int)(__int64)(100.0f / (float)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
}

static void __fastcall UIRestartSetMusicStep(RESTARTMENUITEM *ptItem)
{
	DWORD nVolume;

	nVolume = (int)D2SoundGetMusicVolume();
	ptItem->nValue = (int)(__int64)((float)(__int64)(DWORD)(ptItem->dwCount - 1) * (nVolume + 1) * 0.01f);
}

static BOOL __cdecl UIRestartCan3DSound(void)
{
	return SoundChanIs3D();
}

static void __fastcall UIRestartOn3DSound(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SoundChanToggle3D();
}

static void __fastcall UIRestartSet3DSound(RESTARTMENUITEM *ptItem)
{
	ptItem->nValue = SoundChanTestMixer3D();
}

static BOOL __cdecl UIRestartCan3DBias(void)
{
	return SoundChanTestMixer3D();
}

static void __fastcall UIRestartOnPositionalBias(RESTARTMENUITEM *ptItem)
{
	D2SoundSetPositionalBias((int)(__int64)(100.0f / (float)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
}

static void __fastcall UIRestartSetPositionalBiasStep(RESTARTMENUITEM *ptItem)
{
	DWORD nBias;

	nBias = (int)D2SoundGetPositionalBias();
	ptItem->nValue = (int)(__int64)((float)(__int64)(DWORD)(ptItem->dwCount - 1) * (nBias + 1) * 0.01f);
}

static BOOL __cdecl UIRestartCanEAX(void)
{
	return SoundChanIsEaxWanted();
}

#line 989

#line 1045
static void __fastcall UIRestartOnEAX(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SoundChanToggleEax();
}

static void __fastcall UIRestartSetEAX(RESTARTMENUITEM *ptItem)
{
	ptItem->nValue = SoundChanTestMixerEax();
}

#line 989
static BOOL __cdecl UIRestartCanMusic(void)
{
	return SoundChanIsActive();
}

#line 944
static BOOL __cdecl UIRestartCanSoundOptions(void)
{
	return SoundChanIsActive();
}

#line 971
static BOOL __cdecl UIRestartCanSound(void)
{
	return SoundChanIsActive();
}

#line 989

#line 1055

#line 1060
static void __fastcall UIRestartOnNPCSpeech(RESTARTMENUITEM *ptItem)
{
	D2SoundSetNpcSpeech(ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(0);
		break;
	case 1:
		NpcSetSpeechAudio(0);
		UITextSetDisplayBeta(1);
		break;
	case 2:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(1);
		break;
	}
}

static void __fastcall UIRestartLoadNPCSpeech(RESTARTMENUITEM *ptItem)
{
	ptItem->nValue = (int)D2SoundGetNpcSpeech();
	if (!SoundChanIsActive())
		return;
	D2SoundSetNpcSpeech(ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(0);
		break;
	case 1:
		NpcSetSpeechAudio(0);
		UITextSetDisplayBeta(1);
		break;
	case 2:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(1);
		break;
	}
}

static void __fastcall UIRestartOnLightQuality(RESTARTMENUITEM *ptItem)
{
	StormSRegSaveValue("Diablo II", "Light Quality", 0, ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		D2GfxSetFlatLighting(1);
		MissileSetLightSwitch(0);
		break;
	case 1:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(0);
		break;
	case 2:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(1);
		break;
	}
}

static void __fastcall UIRestartLoadLightQuality(RESTARTMENUITEM *ptItem)
{
	StormSRegLoadValue("Diablo II", "Light Quality", 0, &ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		D2GfxSetFlatLighting(1);
		MissileSetLightSwitch(0);
		break;
	case 1:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(0);
		break;
	case 2:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(1);
		break;
	}
}

#line 1055
static BOOL __cdecl UIRestartCanNPCSpeech(void)
{
	return SoundChanIsActive();
}

#line 1143
static void __fastcall UIRestartOnBlendShadow(RESTARTMENUITEM *ptItem)
{
	StormSRegSaveValue("Diablo II", "Blended Shadows", 0, ptItem->nValue);
	D2GfxSetBlendShadow(ptItem->nValue);
}

static void __fastcall UIRestartLoadBlendShadow(RESTARTMENUITEM *ptItem)
{
	StormSRegLoadValue("Diablo II", "Blended Shadows", 0, &ptItem->nValue);
	D2GfxSetBlendShadow(ptItem->nValue);
}

#line 2102
BOOL __fastcall UIRestartTestFlagNoTrade(BOOL fArg)
{
	if (fArg && !UIGetState(23))
		return TRUE;
	return FALSE;
}

#line 1155
static void __fastcall UIRestartOnResolution(RESTARTMENUITEM *ptItem)
{
	DWORD dwMode;

	StormSRegSaveValue("Diablo II", "Resolution", 0, ptItem->nValue);
	dwMode = 0;
	switch (ptItem->nValue)
	{
	case 1:
		dwMode = 2;
		break;
	}
	ClientSetResolution(dwMode);
}

static void __fastcall UIRestartSetResolution(RESTARTMENUITEM *ptItem)
{
	DWORD dwMode;

	StormSRegLoadValue("Diablo II", "Resolution", 0, &ptItem->nValue);
	dwMode = 0;
	switch (ptItem->nValue)
	{
	case 1:
		dwMode = 2;
		break;
	}
	ClientSetResolution(dwMode);
}

static BOOL __cdecl UIRestartCanPerspective(void)
{
	return D2GfxGetPerspectiveAllowed();
}

static void __fastcall UIRestartOnPerspective(RESTARTMENUITEM *ptItem)
{
	StormSRegSaveValue("Diablo II", "Perspective", 0, ptItem->nValue);
	D2GfxSetPerspective(ptItem->nValue);
	ViewSetRect(sgdwView, 0, 0, gnViewWidth, gnVisibleHeight);
}

static void __fastcall UIRestartLoadPerspective(RESTARTMENUITEM *ptItem)
{
	StormSRegLoadValue("Diablo II", "Perspective", 0, &ptItem->nValue);
	if (D2GfxGetPerspectiveAllowed())
	{
		StormSRegSaveValue("Diablo II", "Perspective", 0, ptItem->nValue);
		D2GfxSetPerspective(ptItem->nValue);
		ViewSetRect(sgdwView, 0, 0, gnViewWidth, gnVisibleHeight);
		return;
	}
	ptItem->nValue = 0;
}

static BOOL __cdecl UIRestartCanGamma(void)
{
	return D2GfxHasGammaControl();
}

static void __fastcall UIRestartOnGamma(RESTARTMENUITEM *ptItem)
{
	DWORD dwGamma;

	dwGamma = (DWORD)(int)(__int64)(200.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue + 55.0f);
	StormSRegSaveValue("Diablo II", "Gamma", 0, dwGamma);
	ClientDisplaySetGamma(dwGamma);
}

static void __fastcall UIRestartLoadGamma(RESTARTMENUITEM *ptItem)
{
	DWORD dwGamma;
	RESTARTX87 flSteps;

	dwGamma = 155;
	StormSRegLoadValue("Diablo II", "Gamma", 0, &dwGamma);
	flSteps = (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1);
	ptItem->nValue = (int)(__int64)(flSteps * (DWORD)(dwGamma - 54) * 0.005f);
	if (D2GfxHasGammaControl())
	{
		DWORD dwNewGamma;

		dwNewGamma = (DWORD)(int)(__int64)(200.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue + 55.0f);
		StormSRegSaveValue("Diablo II", "Gamma", 0, dwNewGamma);
		ClientDisplaySetGamma(dwNewGamma);
	}
}

static void __fastcall UIRestartOnContrast(RESTARTMENUITEM *ptItem)
{
	StormSRegSaveValue("Diablo II", "Contrast", 0, (DWORD)(int)(__int64)(100.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
	D2GfxQueryRenderer(11, ptItem->nValue);
	D2GfxSetGamma(0);
}

static void __fastcall UIRestartLoadContrast(RESTARTMENUITEM *ptItem)
{
	DWORD dwContrast;
	RESTARTX87 flSteps;

	dwContrast = D2GfxGetDisplayType() != 4 ? 100 : 0;
	StormSRegLoadValue("Diablo II", "Contrast", 0, &dwContrast);
	flSteps = (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1);
	ptItem->nValue = (int)(__int64)(flSteps * (DWORD)(dwContrast + 1) * 0.01f);
	StormSRegSaveValue("Diablo II", "Contrast", 0, (DWORD)(int)(__int64)(100.0f / flSteps * (DWORD)ptItem->nValue));
	D2GfxQueryRenderer(11, ptItem->nValue);
	D2GfxSetGamma(0);
}

static void __fastcall UIRestartOnAutoMapMode(RESTARTMENUITEM *ptItem)
{
	if (ptItem->nValue > 2)
		ptItem->nValue = 0;
	UIAutomapSetMode(ptItem->nValue);
	StormSRegSaveValue("Diablo II", "AutoMapMode", 0, ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapMode(RESTARTMENUITEM *ptItem)
{
	DWORD dwValue;

	StormSRegLoadValue("Diablo II", "AutoMapMode", 0, &dwValue);
	if (dwValue > 2)
		dwValue = 0;
	UIAutomapSetMode(dwValue);
	ptItem->nValue = UIAutomapGetMode();
}

static void __fastcall UIRestartOnAutoMapFade(RESTARTMENUITEM *ptItem)
{
	if (ptItem->nValue > 4)
		ptItem->nValue = 0;
	UIAutomapSetFades(ptItem->nValue);
	StormSRegSaveValue("Diablo II", "AutoMapFade", 0, ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapFade(RESTARTMENUITEM *ptItem)
{
	DWORD dwValue;

	StormSRegLoadValue("Diablo II", "AutoMapFade", 0, &dwValue);
	if (dwValue > 4)
	{
		dwValue = 0;
		UIAutomapSetFades(dwValue);
	}
	ptItem->nValue = UIAutomapGetFades();
}

static void __fastcall UIRestartOnAutoMapCenter(RESTARTMENUITEM *ptItem)
{
	UIAutomapSetCenters((BOOL)ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapCenter(RESTARTMENUITEM *ptItem)
{
	ptItem->nValue = UIAutomapGetCenters();
}

static void __fastcall UIRestartOnAutoMapParty(RESTARTMENUITEM *ptItem)
{
	UIAutomapSetParty((BOOL)ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapParty(RESTARTMENUITEM *ptItem)
{
	ptItem->nValue = UIAutomapGetParty();
}

static BOOL __cdecl UIRestartCanAutoMapPartyNames(void)
{
	return UIAutomapGetParty();
}

static void __fastcall UIRestartOnAutoMapPartyNames(RESTARTMENUITEM *ptItem)
{
	UIAutomapSetPartyNames((BOOL)ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapPartyNames(RESTARTMENUITEM *ptItem)
{
	ptItem->nValue = UIAutomapGetParty() && UIAutomapGetPartyNames();
}

static void __fastcall UIRestartOnPrevious(void)
{
	UIRestartOpenMenu(0, 0);
}

static void __fastcall UIRestartOnSPrevious(void)
{
	UIRestartOpenMenu(0, 1);
}

void __stdcall UIRestartMenuOnLButtonDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;
	int nIndex;

	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	nIndex = UIRestartFindItemAt(nY);
	if (nIndex != -1)
		sgnMenuSel10140140 = nIndex;
	UIRestartSelectOrDragAt(nX, nY);
	sgdwMenuButtonDown = 1;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
}

static int __fastcall UIRestartFindItemAt(int nY)
{
	int nHalf;
	int nMiddle;
	int nIndex;
	int i;

	nIndex = -1;
	nHalf = sgptMenuInfo->nItemHeight * sgptMenuInfo->nNumItems / 2;
	nMiddle = (gnScreenHeight - 80) / 2;
	if (nY > nMiddle - nHalf && nY < nMiddle + nHalf)
	{
		for (i = 0; i < sgptMenuInfo->nNumItems; i++)
		{
			if (sgptMenuItem[i].nY && nY >= sgptMenuItem[i].nY + sgptMenuInfo->nNumItems)
				nIndex = i;
		}
		if (nIndex < 0)
			return nIndex;
		if (sgptMenuItem[nIndex].nType == -1 || (sgptMenuItem[nIndex].pfnEnabled && !sgptMenuItem[nIndex].pfnEnabled()))
			nIndex = -1;
	}
	return nIndex;
}

static void __fastcall UIRestartSelectOrDragAt(int nX, int nY)
{
	RESTARTMENUITEM *ptItem;
	int nOld;
	int nLeft;
	int nSlider;
	int nStart;

	if (!sgdwSliderHeld)
	{
		if (UIRestartFindItemAt(nY) != sgnMenuSel10140140)
			return;
	}
	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		ptItem = &sgptMenuItem[sgnMenuSel10140140];
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 2:
			nLeft = gnScreenWidth / 2 - 59;
			nSlider = gnScreenWidth / 2 - 60;
			if (!ptItem->hButtonCelFile)
			{
				nLeft = gnScreenWidth / 2 - 144;
				nSlider = gnScreenWidth / 2 - 145;
			}
			if (sgdwSliderHeld || (nX > nLeft && nX < nLeft + 289))
			{
				nStart = nSlider + 12;
				if (nX < nStart)
					ptItem->nValue = 0;
				else if (nX > nStart + 265)
					ptItem->nValue = ptItem->dwCount - 1;
				else
					ptItem->nValue = (int)(__int64)((RESTARTX87)(nX - nStart) / (265.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * 0.5f) + 1.0f) / 2;
				sgdwSliderHeld = 1;
			}
		}
	}
	ptItem = &sgptMenuItem[sgnMenuSel10140140];
	if (nOld != sgptMenuItem[sgnMenuSel10140140].nValue)
	{
		if (ptItem->pfnOnChoose)
			ptItem->pfnOnChoose(ptItem, 0);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
}

void __stdcall UIRestartMenuOnLButtonUp(_PARAMS *ptMsg)
{
	int nY;

	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgdwMenuButtonDown)
	{
		if (UIRestartFindItemAt(nY) == sgnMenuSel10140140)
			UIRestartChooseSelected(ptMsg);
	}
	GameButtonsRelease();
	sgdwMenuButtonDown = 0;
	sgdwSliderHeld = 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
#line 1316
	StormSMsgBreakHandlerChain(ptMsg);
}

static void __fastcall UIRestartChooseSelected(_PARAMS *ptMsg)
{
	RESTARTMENUITEM *ptItem;

	ptItem = &sgptMenuItem[sgnMenuSel10140140];
	if (ptItem->pfnEnabled && !ptItem->pfnEnabled())
		return;
	ptItem = &sgptMenuItem[sgnMenuSel10140140];
	switch (ptItem->nType)
	{
	case 0:
		if (!ptItem->pfnOnChoose)
			return;
		ptItem->pfnOnChoose(ptItem, (DWORD)ptMsg);
		SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
		return;
	case 1:
		sgptMenuItem[sgnMenuSel10140140].nValue++;
		if ((DWORD)sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
			sgptMenuItem[sgnMenuSel10140140].nValue = 0;
		if (sgptMenuItem[sgnMenuSel10140140].pfnOnChoose)
			sgptMenuItem[sgnMenuSel10140140].pfnOnChoose(&sgptMenuItem[sgnMenuSel10140140], (DWORD)ptMsg);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
		return;
	}
}

void __stdcall UIRestartMenuOnDownKey(_PARAMS *ptMsg)
{
	for (;;)
	{
		sgnMenuSel10140140++;
		if (sgnMenuSel10140140 > sgptMenuInfo->nNumItems - 1)
			sgnMenuSel10140140 = 0;
		if (sgptMenuItem[sgnMenuSel10140140].nType == -1)
			continue;
		if (sgptMenuItem[sgnMenuSel10140140].pfnEnabled && !sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
			continue;
		break;
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnUpKey(_PARAMS *ptMsg)
{
	for (;;)
	{
		sgnMenuSel10140140--;
		if (sgnMenuSel10140140 < 0)
			sgnMenuSel10140140 = sgptMenuInfo->nNumItems - 1;
		if (sgptMenuItem[sgnMenuSel10140140].nType == -1)
			continue;
		if (sgptMenuItem[sgnMenuSel10140140].pfnEnabled && !sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
			continue;
		break;
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnLeftKey(_PARAMS *ptMsg)
{
	DWORD nOld;

	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 1:
			--sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = sgptMenuItem[sgnMenuSel10140140].dwCount - 1;
			break;
		case 2:
			--sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = 0;
			break;
		}
	}
	if (nOld != sgptMenuItem[sgnMenuSel10140140].nValue)
	{
		if (sgptMenuItem[sgnMenuSel10140140].pfnOnChoose)
			sgptMenuItem[sgnMenuSel10140140].pfnOnChoose(&sgptMenuItem[sgnMenuSel10140140], 0);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnRightKey(_PARAMS *ptMsg)
{
	DWORD nOld;

	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 1:
			++sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = 0;
			break;
		case 2:
			++sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = sgptMenuItem[sgnMenuSel10140140].dwCount - 1;
			break;
		}
	}
	if (nOld != sgptMenuItem[sgnMenuSel10140140].nValue)
	{
		if (sgptMenuItem[sgnMenuSel10140140].pfnOnChoose)
			sgptMenuItem[sgnMenuSel10140140].pfnOnChoose(&sgptMenuItem[sgnMenuSel10140140], 0);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	StormSMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnEnterKey(_PARAMS *ptMsg)
{
	UIRestartChooseSelected(ptMsg);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
#line 1467
	StormSMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIRestartLoadMenu(RESTARTMENUINFO *ptMenuInfo, RESTARTMENUITEM *ptMenuItem)
{
	int ii;
	DWORD jj;

#line 1316
	D2ASSERT(ptMenuInfo);
#line 1317
	D2ASSERT(ptMenuItem);
	char szPath[MAX_PATH] = "";
	char szLanguage[4] = "";
	D2LangStrGetLanguageName(szLanguage, 0);
	for (ii = 0; ii < ptMenuInfo->nNumItems; ii++)
	{
		if (ptMenuItem[ii].fExpansion && !FogIsExpansion())
			continue;
		if (ptMenuItem[ii].pcButtonFile[0])
		{
			sprintf(szPath, "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, ptMenuItem[ii].pcButtonFile);
			ptMenuItem[ii].hButtonCelFile = ArchiveLoadCel(szPath, 0);
			if (ptMenuItem[ii].nType == 1)
			{
#line 1377
				D2ASSERT(ptMenuItem[ii].dwCount > 0 && ptMenuItem[ii].dwCount <= MAX_CHOICE);
				for (jj = 0; jj < ptMenuItem[ii].dwCount; jj++)
				{
#line 1380
					D2ASSERT(ptMenuItem[ii].pcChoiceFile[jj][0] != 0);
					sprintf(szPath, "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, ptMenuItem[ii].pcChoiceFile[jj]);
					ptMenuItem[ii].ahChoiceCelFiles[jj] = ArchiveLoadCel(szPath, 0);
				}
			}
		}
		if (ptMenuItem[ii].pfnLoad)
			ptMenuItem[ii].pfnLoad(&ptMenuItem[ii], 0);
	}
}

void __fastcall UIRestartInitMenus(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFrames;
	int nWidth;
	int nFrameWidth;
	int i;

	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo100ff840, sgtRestartMenus.atMenuItem100ff858);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10100518, sgtRestartMenus.atMenuItem10100530);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10101a70, sgtRestartMenus.atMenuItem10101a88);
	if (FogIsExpansion())
	{
		UIRestartLoadMenu(sgtRestartMenus.atMenuInfoVideoEx, sgtRestartMenus.atMenuItemVideoEx);
		UIRestartLoadMenu(sgtRestartMenus.atMenuInfoAutoMapEx, sgtRestartMenus.atMenuItemAutoMapEx);
	}
	else
	{
		UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10103c88, sgtRestartMenus.atMenuItem10103ca0);
		UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10105620, sgtRestartMenus.atMenuItem10105638);
	}
	sgptMenuInfo = sgtRestartMenus.atMenuInfo100ff840;
	sgptMenuItem = sgtRestartMenus.atMenuItem100ff858;
	char szPath[MAX_PATH] = "";
	sprintf(szPath, "%s\\UI\\Widgets\\OptBar", "DATA\\GLOBAL");
	sghOptBar = ArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\Widgets\\OptBarC", "DATA\\GLOBAL");
	sghOptBarC = ArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\Widgets\\OptSkull", "DATA\\GLOBAL");
	sghOptSkull = ArchiveLoadCel(szPath, 0);
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = UIGetPentagramFile();
	dwFrames = D2CMPCelFileGetNumFrames(tCelContext.hCelFile);
	nWidth = 0;
	for (tCelContext.dwFrame = 0; tCelContext.dwFrame < dwFrames; tCelContext.dwFrame++)
	{
		nFrameWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
		if (nWidth <= nFrameWidth)
			nWidth = nFrameWidth;
	}
	sgnPentagramWidth = nWidth;
}

void __fastcall UIRestartUnloadMenu(RESTARTMENUINFO *ptMenuInfo, RESTARTMENUITEM *ptMenuItem)
{
	int ii;
	DWORD jj;

#line 1466
	D2ASSERT(ptMenuInfo);
#line 1467
	D2ASSERT(ptMenuItem);
	for (ii = 0; ii < ptMenuInfo->nNumItems; ii++)
	{
		if (ptMenuItem[ii].hButtonCelFile)
		{
			ArchiveFreeCel(ptMenuItem[ii].hButtonCelFile);
			ptMenuItem[ii].hButtonCelFile = NULL;
		}
		if (ptMenuItem[ii].nType == 1)
		{
#line 1496
			D2ASSERT(ptMenuItem[ii].dwCount > 0 && ptMenuItem[ii].dwCount <= MAX_CHOICE);
			for (jj = 0; jj < ptMenuItem[ii].dwCount; jj++)
			{
				if (ptMenuItem[ii].ahChoiceCelFiles[jj])
				{
					ArchiveFreeCel(ptMenuItem[ii].ahChoiceCelFiles[jj]);
					ptMenuItem[ii].ahChoiceCelFiles[jj] = NULL;
				}
			}
		}
	}
}

void __fastcall UIRestartShutdownMenus(void)
{
	sgptMenuInfo = NULL;
	sgptMenuItem = NULL;
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10101a70, sgtRestartMenus.atMenuItem10101a88);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10100518, sgtRestartMenus.atMenuItem10100530);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo100ff840, sgtRestartMenus.atMenuItem100ff858);
	if (FogIsExpansion())
	{
		UIRestartUnloadMenu(sgtRestartMenus.atMenuInfoVideoEx, sgtRestartMenus.atMenuItemVideoEx);
		UIRestartUnloadMenu(sgtRestartMenus.atMenuInfoAutoMapEx, sgtRestartMenus.atMenuItemAutoMapEx);
	}
	else
	{
		UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10103c88, sgtRestartMenus.atMenuItem10103ca0);
		UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10105620, sgtRestartMenus.atMenuItem10105638);
	}
	if (sghOptBar)
	{
		ArchiveFreeCel(sghOptBar);
		sghOptBar = NULL;
	}
	if (sghOptBarC)
	{
		ArchiveFreeCel(sghOptBarC);
		sghOptBarC = NULL;
	}
	if (sghOptSkull)
	{
		ArchiveFreeCel(sghOptSkull);
		sghOptSkull = NULL;
	}
}

void __fastcall UIRestartOpenMenu(BOOL fClose, DWORD dwMenu)
{
	DWORD i;

	if (fClose)
	{
		for (i = 0; i < NUM_UI; i++)
		{
			sgatRestartUiRecs[i].dwWasOpen = 0;
			if (sgatRestartUiRecs[i].dwCloseOnMenu)
			{
				if (sgatRestartUiRecs[i].dwRestore)
					sgatRestartUiRecs[i].dwWasOpen = UIGetState(i);
				if (UIGetState(i))
					UIChangeState(i, 1, 0);
			}
		}
	}
	UIChangeState(9, 0, 0);
	switch (dwMenu)
	{
	case 0:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo100ff840;
		sgptMenuItem = sgtRestartMenus.atMenuItem100ff858;
		break;
	case 1:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo10100518;
		sgptMenuItem = sgtRestartMenus.atMenuItem10100530;
		break;
	case 2:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo10101a70;
		sgptMenuItem = sgtRestartMenus.atMenuItem10101a88;
		break;
	case 3:
		if (FogIsExpansion())
		{
			sgptMenuInfo = sgtRestartMenus.atMenuInfoVideoEx;
			sgptMenuItem = sgtRestartMenus.atMenuItemVideoEx;
		}
		else
		{
			sgptMenuInfo = sgtRestartMenus.atMenuInfo10103c88;
			sgptMenuItem = sgtRestartMenus.atMenuItem10103ca0;
		}
		break;
	case 4:
		if (FogIsExpansion())
		{
			sgptMenuInfo = sgtRestartMenus.atMenuInfoAutoMapEx;
			sgptMenuItem = sgtRestartMenus.atMenuItemAutoMapEx;
		}
		else
		{
			sgptMenuInfo = sgtRestartMenus.atMenuInfo10105620;
			sgptMenuItem = sgtRestartMenus.atMenuItem10105638;
		}
		break;
	}
	sgnMenuSel10140140 = sgptMenuInfo->nNumItems - 1;
	if (dwMenu == 5)
		sgnMenuSel10140140 = 1;
}

void __fastcall UIRestartCloseMenu(BOOL fRestore)
{
	DWORD i;

	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	if (fRestore)
	{
		for (i = 0; i < NUM_UI; i++)
		{
			if (sgatRestartUiRecs[i].dwWasOpen)
				UIChangeState(i, 0, 0);
		}
	}
}

static __inline void __fastcall UIRestartDrawSlider(RESTARTMENUITEM *ptItem, int nItemY, DWORD dwMode, BOOL fCompact)
{
	D2CELCONTEXT tKnob;
	HCELFILE hBar;
	int nY;
	int nBase;
	int nLeft;
	int nKnob;
	int nKnobY;
	int nBoxesY;
	int nFill;
	int nBarX;
	DWORD dwAlign;
	int k;

	nY = sgptMenuInfo->nSliderY + nItemY;
	nBase = fCompact ? gnScreenWidth / 2 - 145 : gnScreenWidth / 2 - 60;
	nKnob = nBase - (int)(__int64)(-265.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue);
	nKnobY = nY - (ptItem->field_120 == 0) - 1;
	nFill = nKnob - nBase + 12;
	nBoxesY = nY - 30;
	nLeft = fCompact ? gnScreenWidth / 2 - 144 : gnScreenWidth / 2 - 59;
	GfxDrawRect(nLeft, nBoxesY, nFill, 30, 0, ptItem->field_120 ? 1 : 2);
	GfxDrawRect(nLeft + nFill, nBoxesY, 289 - nFill, 30, 0, ptItem->field_120 != 0);
	nBarX = gnScreenWidth / 2 + 230;
	dwAlign = 2;
	if (fCompact)
	{
		nBarX = gnScreenWidth / 2;
		dwAlign = 1;
	}
	hBar = ptItem->field_120 ? sghOptBarC : sghOptBar;
	D2WinFontDrawCelFile(hBar, nBarX, nY, dwAlign, dwMode, -1);
	for (k = 0; k < 18; k++)
		((DWORD *)&tKnob)[k] = 0;
	tKnob.hCelFile = sghOptSkull;
	D2gfxScaleDrawCel(&tKnob, nKnob, nKnobY, -1, dwMode, 0);
}

void __fastcall UIRestartDrawMenu(void)
{
	D2CELCONTEXT tCelContext;
	RESTARTMENUITEM *ptItem;
	int nCursorX;
	int nCursorY;
	int nTop;
	int nIndex;
	DWORD dwMode;
	BOOL fEnabled;
	int nItemY;
	int nY;
	int nX;
	int nSelY;
	int nShown;
	int i, k;

#line 1726
	D2ASSERT(sgptMenuInfo);
#line 1727
	D2ASSERT(sgptMenuItem);
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	nTop = (gnScreenHeight - 80) / 2 - sgptMenuInfo->nItemHeight * sgptMenuInfo->nNumItems / 2;
	if (sgnMenuCursorY != nCursorY || sgnMenuCursorX != nCursorX)
	{
		sgnMenuCursorY = nCursorY;
		sgnMenuCursorX = nCursorX;
		if (sgdwMenuButtonDown)
			UIRestartSelectOrDragAt(nCursorX, nCursorY);
		else
		{
			nIndex = UIRestartFindItemAt(nCursorY);
			if (nIndex != -1)
				sgnMenuSel10140140 = nIndex;
		}
	}
	nShown = 0;
	for (i = 0; i < sgptMenuInfo->nNumItems; i++)
	{
		sgptMenuItem[i].nY = 0;
		if (sgptMenuItem[i].fExpansion && !FogIsExpansion())
			continue;
		ptItem = &sgptMenuItem[i];
		fEnabled = !ptItem->pfnEnabled || ptItem->pfnEnabled();
		dwMode = fEnabled ? 5 : 1;
		ptItem = &sgptMenuItem[i];
		if (ptItem->pfnRefresh)
			ptItem->pfnRefresh(ptItem, 0);
		nItemY = sgptMenuInfo->nItemHeight * nShown + nTop;
		nY = sgptMenuInfo->nButtonY + nItemY;
		sgptMenuItem[i].nY = nItemY;
		switch (sgptMenuItem[i].nType + 1)
		{
		case 0:
		case 1:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, gnScreenWidth / 2, nY, 1, dwMode, -1);
			break;
		case 2:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, gnScreenWidth / 2 - 230, nY, 0, dwMode, -1);
			D2WinFontDrawCelFile(sgptMenuItem[i].ahChoiceCelFiles[sgptMenuItem[i].nValue], gnScreenWidth / 2 + 230, nY, 2, dwMode, -1);
			break;
		case 3:
			if (sgptMenuItem[i].hButtonCelFile)
				D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, gnScreenWidth / 2 - 230, nY, 0, dwMode, -1);
			UIRestartDrawSlider(&sgptMenuItem[i], nItemY, dwMode, !sgptMenuItem[i].hButtonCelFile);
			break;
		}
		nShown++;
	}
	for (k = 0; k < 18; k++)
		((DWORD *)&tCelContext)[k] = 0;
	tCelContext.hCelFile = UIGetPentagramFile();
	if (sgnPentagramFrame)
		tCelContext.dwFrame = 8 - sgnPentagramFrame;
	else
		tCelContext.dwFrame = 0;
	nSelY = sgptMenuItem[sgnMenuSel10140140].nY + sgptMenuInfo->nPentagramY;
	D2gfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - sgnPentagramWidth - 249, nSelY, -1, 5, 0);
	tCelContext.dwFrame = sgnPentagramFrame;
	D2gfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 + 249, nSelY, -1, 5, 0);
	if (UITestAnimTickDue())
		sgnPentagramFrame = (sgnPentagramFrame + 1) % 8;
}

#line 1803

void __fastcall UIRestartLoadAlwaysRun(void)
{
	DWORD dwValue;

	dwValue = 0;
	StormSRegLoadValue("Diablo II", "Always Run", 0, &dwValue);
	GameSetAlwaysRun(dwValue);
}

void __fastcall UIRestartSaveAlwaysRun(void)
{
	StormSRegSaveValue("Diablo II", "Always Run", 0, GameGetAlwaysRun());
}

void __fastcall UIRestartDrawMiniPanel(void)
{
	D2CELCONTEXT tCelContext;
	BOOL fPanels;
	BOOL fSides;
	int nCount;
	int i;

	fPanels = FALSE;
	if (UIGetState(23) || UIGetState(25) || UIGetState(26) || UIGetState(12) || UIGetState(28) || UIGetState(29) || UIGetState(24) || UIGetState(3) || UIGetState(16) || UIGetState(22) || UIGetState(36) || UIGetState(2) || UIGetState(15) || UIGetState(20) || UIGetState(27))
	{
		fPanels = TRUE;
		sgdwMiniPanelShiftRight = TRUE;
	}
	else
		sgdwMiniPanelShiftRight = FALSE;
	if (UIGetState(36))
	{
		fPanels = TRUE;
		sgdwMiniPanelShiftRight = TRUE;
	}
	fSides = FALSE;
	if (UIGetState(23) || UIGetState(25) || UIGetState(28) || UIGetState(26) || UIGetState(12) || UIGetState(24) || UIGetState(27) || UIGetState(3))
	{
		fSides = TRUE;
		sgdwMiniPanelShiftLeft = TRUE;
	}
	if ((UIGetState(31) || UIPanelTestBeltHasUpperRows()) && UIPanelGetBeltRowCount() > 1)
	{
		fSides = TRUE;
		sgdwMiniPanelShiftLeft = TRUE;
	}
	if (UIGetState(1) || UIGetState(4))
	{
		fSides = TRUE;
		sgdwMiniPanelShiftLeft = TRUE;
	}
	else
		sgdwMiniPanelShiftLeft = FALSE;
	if (fPanels && !fSides)
	{
		for (i = 0; i < 18; i++)
			((DWORD *)&tCelContext)[i] = 0;
		tCelContext.hCelFile = sghMiniPanel;
		D2gfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 + 56 : gnScreenWidth / 2 + 35) - 2, gnScreenHeight - 47, -1, 5, 0);
		UIRestartSetMiniButtons(3);
		nCount = 8;
		if (sgdwMiniPanelSingle)
			nCount = 7;
		for (i = 0; i < nCount; i++)
		{
			if (sgadwMiniButtonsHeld[i] == 1)
				UIRestartDrawMiniButton(sgadwMiniButtonFrames[i] + 1, sganMiniButtonX[i], sganMiniButtonY[i], 1);
			else
				UIRestartDrawMiniButton(sgadwMiniButtonFrames[i], sganMiniButtonX[i], sganMiniButtonY[i], 1);
		}
		UIRestartDrawMiniHint(3);
		sgdwMiniPanelCovered = 0;
	}
	if (!fPanels && !fSides)
	{
		for (i = 0; i < 18; i++)
			((DWORD *)&tCelContext)[i] = 0;
		tCelContext.hCelFile = sghMiniPanel;
		D2gfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 - 74 : gnScreenWidth / 2 - 84) - 3, gnScreenHeight - 47, -1, 5, 0);
		UIRestartSetMiniButtons(2);
		UIRestartDrawMiniButtons(1);
		UIRestartDrawMiniHint(2);
		sgdwMiniPanelCovered = 0;
	}
	if (!fPanels && fSides)
	{
		UIRestartDrawMiniPanelPic(1);
		UIRestartSetMiniButtons(1);
		UIRestartDrawMiniButtons(1);
		UIRestartDrawMiniHint(1);
		sgdwMiniPanelCovered = 0;
	}
	if (fPanels && fSides)
	{
		UIRestartDrawMiniPanelPic(0);
		UIRestartSetMiniButtons(0);
		UIRestartDrawMiniButtons(0);
		UIRestartDrawMiniHint(0);
		sgdwMiniPanelCovered = 1;
	}
}

static void __fastcall UIRestartDrawMiniPanelPic(DWORD dwState)
{
	D2CELCONTEXT tCelContext;
	int i;
	if (!dwState)
		return;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = sghMiniPanel;
	switch (dwState)
	{
	case 1:
		D2gfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 205, gnScreenHeight - 47, -1, 5, 0);
		break;
	case 2:
		D2gfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 - 74 : gnScreenWidth / 2 - 84) - 3, gnScreenHeight - 47, -1, 5, 0);
		break;
	case 3:
		D2gfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 + 56 : gnScreenWidth / 2 + 35) - 2, gnScreenHeight - 47, -1, 5, 0);
		break;
	}
}
static void __fastcall UIRestartDrawMiniButton(DWORD dwFrame, int nX, int nY, DWORD dwUnused)
{
	D2CELCONTEXT tCelContext;
	int i;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = sghMiniPanelBtn;
	tCelContext.dwFrame = dwFrame;
	D2gfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
}

static void __fastcall UIRestartSetMiniButtons(DWORD dwState)
{
	BOOL fSingle;
	int nCount;
	int nFrameSkip;
	int nSkip;
	int nMiddle;
	int nX;
	int nY;
	int i;

	fSingle = sgdwMiniPanelSingle;
	nFrameSkip = 0;
	nCount = 8;
	if (fSingle)
		nCount = 7;
	nSkip = 0;
	if (!dwState)
		return;
	nMiddle = gnScreenWidth / 2;
	nX = nMiddle - 84;
	if (fSingle)
		nX = nMiddle - 74;
	nY = gnScreenHeight - 50;
	if (dwState == 1)
		nX = nMiddle - 202;
	else if (dwState == 3)
		nX = fSingle ? nMiddle + 57 : nMiddle + 35;
	sganMiniButtonX[0] = nX;
	sganMiniButtonY[0] = nY;
	sgadwMiniButtonKinds[0] = 0;
	sgadwMiniButtonFrames[0] = 0;
	nX += 21;
	for (i = 1; i < nCount; i++)
	{
		sganMiniButtonX[i] = nX;

		if (fSingle)
		{
			sganMiniButtonY[i] = nY; if (i == 3)
			{
				nFrameSkip += 2;
				nSkip++;
			}
			sgadwMiniButtonKinds[i] = nSkip + i;
			sgadwMiniButtonFrames[i] = nFrameSkip + i * 2;
		}
		else
		{
			sganMiniButtonY[i] = nY; sgadwMiniButtonKinds[i] = i;
			sgadwMiniButtonFrames[i] = i + i;
		}
		nX += 21;
	}
}

static void __fastcall UIRestartDrawMiniButtons(DWORD dwState)
{
	D2CELCONTEXT tHeld;
	D2CELCONTEXT tCelContext;
	int nCount;
	int i, k;

	nCount = 8;
	if (!dwState)
		return;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	for (i = 0; i < nCount; i++)
	{
		if (sgadwMiniButtonsHeld[i] == 1)
		{
			for (k = 0; k < 18; k++)
				((DWORD *)&tHeld)[k] = 0;
			tHeld.hCelFile = sghMiniPanelBtn;
			tHeld.dwFrame = sgadwMiniButtonFrames[i] + 1;
			D2gfxScaleDrawCel(&tHeld, sganMiniButtonX[i], sganMiniButtonY[i], -1, 5, 0);
		}
		else
		{
			for (k = 0; k < 18; k++)
				((DWORD *)&tCelContext)[k] = 0;
			tCelContext.hCelFile = sghMiniPanelBtn;
			tCelContext.dwFrame = sgadwMiniButtonFrames[i];
			D2gfxScaleDrawCel(&tCelContext, sganMiniButtonX[i], sganMiniButtonY[i], -1, 5, 0);
		}
	}
}

static void __fastcall UIRestartDrawMiniHint(DWORD dwState)
{

	int nCursorX;
	int nCursorY;
	int nShift;
	int nCount;
	int nX;
	int nY;
	DWORD dwString;
	BOOL fKeys;
	DWORD dwCommand;
	BOOL fSingleLocal;
	int i, k;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	nShift = 0;
	fSingleLocal = sgdwMiniPanelSingle;
	nCount = 8;
	if (fSingleLocal)
		nCount = 7;
	if (!dwState)
		return;
	if (dwState == 1)
		nShift = -118;
	else if (dwState == 3)
		nShift = 119;
	if (nCursorX <= nShift + gnScreenWidth / 2 - 84 || nCursorX >= nShift + gnScreenWidth / 2 + 89 || nCursorY <= gnScreenHeight - 69 || nCursorY >= gnScreenHeight - 47 || nCount <= 0)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (nCursorX <= sganMiniButtonX[i] || nCursorX >= sganMiniButtonX[i] + 20)
			continue;
		nX = sganMiniButtonX[i];
		nY = sganMiniButtonY[i];
		fKeys = FALSE;
		dwCommand = 57;
		switch (sgadwMiniButtonKinds[i])
		{
		case 0: dwString = 4169; fKeys = TRUE; dwCommand = 0; break;
		case 1: fKeys = TRUE; dwString = 4170; dwCommand = 1; break;
		case 2: dwString = 4171; fKeys = TRUE; dwCommand = 12; break;
		case 3: dwString = 4172; fKeys = TRUE; dwCommand = 2; break;
		case 4: dwString = 4173; fKeys = TRUE; dwCommand = 7; break;
		case 5: dwString = 4174; fKeys = TRUE; dwCommand = 3; break;
		case 6: dwString = 4175; fKeys = TRUE; dwCommand = 4; break;
		case 7: dwString = 4176; break;
		default: continue;
		}
		Unicode wszText[200];
		D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
		if (fKeys && dwCommand != 57)
		{
			Unicode wszKey[30];
			if (UICmdTblFindKey(dwCommand, 1) != 65535)
			{
				for (k = 0; k < 15; k++)
					((DWORD *)wszKey)[k] = 0;
				D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyName(dwCommand, 1));
				D2LangUnicodestrcat(wszText, wszKey);
			}
			if (UICmdTblFindKey(dwCommand, 0) != 65535)
			{
				for (k = 0; k < 15; k++)
					((DWORD *)wszKey)[k] = 0;
				D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyName(dwCommand, 0));
				D2LangUnicodestrcat(wszText, wszKey);
			}
		}
		D2WinFontSetHoverText(wszText, nX - 3, nY - 26, 0, 1);
	}
}

#line 2109

void __stdcall UIRestartMiniOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nCount;
	int nX;
	int nY;
	int nShift;
	int i;

	ptPlayer = UnitGetPlayer();
	if (!sgdwMiniButtonDown)
		return;
	sgdwMiniButtonDown = 0;
	if (!ptPlayer || !ptPlayer->ptInventory || D2CommonINVENTORYGetCursorItem(ptPlayer->ptInventory))
		return;
	if (CursorGetState() != 7)
		CursorSetHeldItem(NULL);
	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	if (!sgdwMiniPanelCovered)
	{
		nShift = 0;
		ptPlayer = UnitGetPlayer();
		nX = (int)(WORD)ptMsg->dwLParam;
		nY = (int)(ptMsg->dwLParam >> 16);
		for (i = 0; i < nCount; i++)
			sgadwMiniButtonsHeld[i] = 0;
		if (UIPanelTestBeltHasUpperRows() && UIPanelGetBeltRowCount() > 1)
			nShift = -118;
		if (sgdwMiniPanelShiftLeft)
			nShift -= 118;
		if (sgdwMiniPanelShiftRight)
			nShift += 119;
		if (nX > nShift + gnScreenWidth / 2 - 84 && nX < nShift + gnScreenWidth / 2 + 89 && nY > gnScreenHeight - 69 && nY < gnScreenHeight - 47)
		{
			for (i = 0; i < nCount; i++)
			{
				if (nX <= sganMiniButtonX[i] || nX >= sganMiniButtonX[i] + 20)
					continue;
				if (sgadwMiniButtonKinds[i] == 7)
					UIRestartPressMiniButton(sgadwMiniButtonKinds[i], i);
				else if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
					UIRestartPressMiniButton(sgadwMiniButtonKinds[i], i);
			}
			GameButtonsRelease();
			GameButtonsClear();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			StormSMsgBreakHandlerChain(ptMsg);
			return;
		}
		ptMsg->dwHandled = 0;
	}
	sgdw10140188 = 0;
}

static void __fastcall UIRestartPressMiniButton(DWORD dwKind, int nIndex)
{
	switch (dwKind)
	{
	case 0:
		if (UIGetState(2))
			UIChangeState(2, 1, 0);
		else
			UIChangeState(2, 2, 0);
		break;
	case 1:
		if (UIGetState(1))
			UIChangeState(1, 1, 0);
		else
			UIChangeState(1, 2, 0);
		break;
	case 2:
		if (UIGetState(4))
			UIChangeState(4, 1, 0);
		else
			UIChangeState(4, 2, 0);
		break;
	case 3:
		if (!GameGetGameType())
			break;
		if (UIGetState(22))
			UIChangeState(22, 1, 0);
		else
			UIChangeState(22, 2, 0);
		break;
	case 4:
		if (UIGetState(10))
			UIChangeState(10, 1, 0);
		else
			UIChangeState(10, 2, 0);
		break;
	case 5:
		if (UIGetState(31))
			UIChangeState(31, 1, 0);
		if (UIGetState(24))
			UIChangeState(24, 1, 0);
		else
			UIChangeState(24, 2, 0);
		break;
	case 6:
		OutputDebugStringA("Panel quest log toggle\n");
		UIQuestLogTogglePanel(0);
		break;
	case 7:
		UICloseOpenPanels(0, 0);
		UIClearOpenDelay();
		UIRestartOpenMenu(1, 0);
		UIEnableOpenDelay();
		UISetOpenDelay();
		break;
	}
}

void __stdcall UIRestartMiniOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nCount;
	int nX;
	int nY;
	int nShift;
	int i;

	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer || !ptPlayer->ptInventory || D2CommonINVENTORYGetCursorItem(ptPlayer->ptInventory) || sgdwMiniPanelCovered)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nShift = 0;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (UIPanelTestBeltHasUpperRows() && UIPanelGetBeltRowCount() > 1)
		nShift = -118;
	if (sgdwMiniPanelShiftLeft)
		nShift -= 118;
	if (sgdwMiniPanelShiftRight)
		nShift += 119;
	if (nX <= nShift + gnScreenWidth / 2 - 84 || nX >= nShift + gnScreenWidth / 2 + 89 || nY <= gnScreenHeight - 69 || nY >= gnScreenHeight - 47)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (nX > sganMiniButtonX[i] && nX < sganMiniButtonX[i] + 20)
		{
			if (sgadwMiniButtonKinds[i] == 7)
				sgadwMiniButtonsHeld[i] = 1;
			else if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
			{
				if (!UIGetState(9))
					sgadwMiniButtonsHeld[i] = 1;
				else if (!GameGetGameType())
				{
					if (i >= 4)
						sgadwMiniButtonsHeld[i] = 1;
				}
				else if (i >= 5)
					sgadwMiniButtonsHeld[i] = 1;
			}
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwMiniButtonDown = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			StormSMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
}

void __fastcall UIRestartInitMiniPanel(void)
{
	int nCount;
	int i;

	if (GameGetGameType())
	{
		sghMiniPanel = UILoadCel("Panel\\minipanel");
		sgdwMiniPanelSingle = 0;
	}
	else
	{
		sghMiniPanel = UILoadCel("Panel\\minipanel_s");
		sgdwMiniPanelSingle = 1;
	}
	sghMiniPanelBtn = UILoadCel("Panel\\minipanelbtn");
	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	for (i = 0; i < nCount; i++)
		sgadwMiniButtonsHeld[i] = 0;
}

void __fastcall UIRestartShutdownMiniPanel(void)
{
	BOOL bClosed = FALSE;

	if (!sgatRestartUiRecs[21].dwWasOpen)
		bClosed = TRUE;
	StormSRegSaveValue("Diablo II", "Mini Panel", 1, bClosed);
	if (sghMiniPanel)
	{
		ArchiveFreeCel(sghMiniPanel);
		sghMiniPanel = NULL;
	}
	if (sghMiniPanelBtn)
	{
		ArchiveFreeCel(sghMiniPanelBtn);
		sghMiniPanelBtn = NULL;
	}
}

BOOL __fastcall UIRestartTestPointOnMiniPanel(int nX, int nY)
{
	if (nX > gnScreenWidth / 2 - 74 && nX < gnScreenWidth / 2 + 71 && nY < gnScreenHeight - 50 && nY > gnScreenHeight - 69)
		return TRUE;
	return FALSE;
}

void __fastcall UIRestartLoadResolution(void)
{
	int nValue;
	DWORD dwMode;

	StormSRegLoadValue("Diablo II", "Resolution", 0, &nValue);
	dwMode = 0;
	switch (nValue)
	{
	case 1:
		dwMode = 2;
		break;
	}
	ClientSetResolution(dwMode);
}

BOOL __fastcall UIRestartTestCursorOnMiniButtons(void)
{
	int nX;
	int nY;
	int nLeft;
	int nBottom;
	int nCount;

	nX = CursorGetX();
	nY = CursorGetY();
	if (!UIGetState(20) || !UIGetState(21))
		return FALSE;
	if (sgdwMiniPanelSingle)
		nLeft = gnScreenWidth / 2 + 56;
	else
		nLeft = gnScreenWidth / 2 + 35;
	nBottom = gnScreenHeight - 50;
	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	if (nX > nLeft && nX < nLeft + nCount * 20 && nY > nBottom - 26 && nY < nBottom)
		return TRUE;
	return FALSE;
}
