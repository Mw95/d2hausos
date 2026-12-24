#ifndef D2RE_D2WIN_TYPES_H
#define D2RE_D2WIN_TYPES_H

#include <windows.h>
#include "D2Lang.h"
#include "D2Win.h"

typedef struct D2CEL D2CEL;

struct D2UNITINFO
{
 	DWORD		dwUnitToken;
 	DWORD		dwComponentToken;
 	DWORD		dwVariantToken;
 	DWORD		dwModeToken;
 	DWORD		dwWClassToken;
 	const char	*pszFileName;
};

struct D2CELCONTEXT
{
 	D2CEL		*hCel;
 	HCELFILE	hCelFile;
 	DWORD		dwFrame;
 	DWORD		dwDirection;
 	DWORD		field_10;
 	DWORD		dwCelsPerDirection;
 	DWORD		dwFlags;
 	BYTE		bUnitFlags;
 	BYTE		bComponent;
 	BYTE		unobserved_1e[2];
 	DWORD		dwUnitType;
 	DWORD		dwClassId;
 	DWORD		dwMode;
 	DWORD		dwOverlayClass;
 	D2UNITINFO	tUnitInfo;
};

enum
{
	D2WIN_EDITBOX = 1,
	D2WIN_IMAGE = 2,
	D2WIN_ANIMIMAGE = 3,
	D2WIN_TEXTBOX = 4,
	D2WIN_SCROLLBAR = 5,
	D2WIN_BUTTON = 6,
	D2WIN_LIST = 7,
	D2WIN_TIMER = 8,
	D2WIN_SMACK = 9,
	D2WIN_PROGRESSBAR = 10,
	D2WIN_POPUP = 11,
	D2WIN_ACCOUNTLIST = 12
};

typedef struct D2WINCONTROL D2WINCONTROL;
typedef struct _PARAMS _PARAMS;

struct _PARAMS
{
 	D2WINCONTROL	*window;
 	DWORD		dwMessage;
 	DWORD		dwWParam;
 	DWORD		dwLParam;
 	DWORD		unobserved_10[2];
 	DWORD		dwHandled;
 	DWORD		dwResult;
};

typedef BOOL (__stdcall *PFNWINMSG)(_PARAMS *ptMsg);
typedef BOOL (__fastcall *PFNWINCONTROL)(D2WINCONTROL *ptControl);

struct D2WINCONTROL
{
 	int			eType;
 	HCELFILE	hCelFile;
 	DWORD		dwFlags;
 	int			nX;
 	int			nY;
 	int			nWidth;
 	int			nHeight;
 	PFNWINCONTROL	pfnDraw;
 	PFNWINCONTROL	pfnUpdate;
 	PFNWINMSG	pfnMouseDown;
 	PFNWINMSG	pfnMouseUp;
 	PFNWINMSG	pfnChar;
 	PFNWINMSG	pfnKey;
 	PFNWINMSG	pfnCallback;
 	PFNWINCONTROL	pfnHitTest;
 	D2WINCONTROL	*ptNextChild;
};

enum
{
	ANIMSTATE_IDLE,
	ANIMSTATE_OVER,
	ANIMSTATE_SELECTING,
	ANIMSTATE_SELECTED,
	ANIMSTATE_DESELECTING
};

struct D2WINFONTDESC
{
 	DWORD		dwFont;
 	DWORD		dwColor;
};

enum
{
	D2WINMSG_MESSAGE,
	D2WINMSG_COMMAND,
	D2WINMSG_KEYUP,
	D2WINMSG_KEYDOWN
};

#define NUM_COMPONENTS			16
#define COF_VERSION				20
#define CELFILE_NUMGAMEDIRECTIONS	64
#define MAXIMUM_NUMBER_OF_EXTRA_DATA_STRINGS	7

#pragma pack(push, 1)
#pragma pack(pop)

typedef struct D2WINEDITBOX D2WINEDITBOX;
typedef void (__stdcall *PFNEDITRETURN)(const Unicode *pwszText);

enum
{
	EDITBOX_PASSWORD = 1,
	EDITBOX_KEEPFOCUS = 2,
	EDITBOX_TABFILTER = 4,
	EDITBOX_MULTILINE = 8,
	EDITBOX_CHAR0E = 16,
	EDITBOX_CHARFF = 32
};

struct D2WINEDITBOX : D2WINCONTROL
{
 	int			nTextMarginX;
 	int			nTextMarginY;
 	int			nMaxTextLength;
 	int			nFirstShown;
 	int			nLastShown;
 	int			nSelectionStart;
 	int			nSelectionEnd;
 	Unicode		wszText[256];
 	int			nCaretPos;
 	DWORD		dwEditBoxFlags;
 	PFNEDITRETURN	pfnEditReturn;
 	PFNEDITKEY	pfnEditKey;
 	PFNEDITPOST	pfnEditPost;
 	D2WINFONTDESC	tFont;
 	D2WINEDITBOX	*ptNextBox;
 	D2WINEDITBOX	*ptPrevBox;
 	BOOL		fMouseDown;
};

#pragma pack(push, 1)
#pragma pack(pop)

#define FONT_DWORDS_MAX			8
#define NUM_FONTS				14

#define MAX_LIST_STRCHARS		256

#define NUM_POPUP_ENTRIES		8

#define MAX_TEXTBOX_COLUMNS		5

enum
{
	TEXTBOX_SELECT = 1,
	TEXTBOX_CENTER = 2,
	TEXTBOX_SCROLLBAR = 4,
	TEXTBOX_KEEPSELECTED = 8,
	TEXTBOX_RIGHT = 16,
	TEXTBOX_NOWRAP = 32,
	TEXTBOX_MARQUEE = 64,
	TEXTBOX_ROLL = 128
};

struct Unicode;
struct D2WINFONTLINE
{
 	Unicode		*pwszText;
 	D2WINFONTLINE	*ptNext;
};

#endif
