#include "D2Client.h"

static void __stdcall ScreenOnClickCloseWindow(_PARAMS *ptMsg);
BOOL __stdcall ScreenDrawEmptyFrame(DWORD dwCount);
BOOL __cdecl ScreenRunBlank(void);
static void __stdcall ScreenOnClickIgnoredFirst(_PARAMS *ptMsg);
static void __stdcall ScreenOnClickIgnoredSecond(_PARAMS *ptMsg);
static void __stdcall ScreenOnClickIgnoredThird(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatScreenHandlers[1] =
	{
		{0, WM_LBUTTONDOWN, ScreenOnClickCloseWindow},
};

#line 57
static void __stdcall ScreenOnClickIgnoredThird(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

#line 15
static void __stdcall ScreenOnClickCloseWindow(_PARAMS *ptMsg)
{
	SendMessageA((HWND)ptMsg->window, WM_CLOSE, 0, 0);
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

#line 51
static void __stdcall ScreenOnClickIgnoredSecond(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

#line 50
void __fastcall ScreenUnusedSortRow(int nA, int nB) { UnitSndChangeMode((UNIT *)(nA * nB + nA / 3 - nB * 5), nA ^ nB); }

#line 22
BOOL __stdcall ScreenDrawEmptyFrame(DWORD dwCount)
{
	if (D2GfxBeginFrame(TRUE, 0, 0, 0))
	{
		D2gfxScaleClearBackBuffer(0);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
	return FALSE;
}

#line 45
static void __stdcall ScreenOnClickIgnoredFirst(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}
#line 51

#line 57

#line 33
BOOL __cdecl ScreenRunBlank(void)
{
	CreateInit();
	WndProcRegister(D2gfxWindowGetHandle(), sgatScreenHandlers, 1);
	WndProcRegisterOne(D2gfxWindowGetHandle(), 0, WM_LBUTTONDOWN, ScreenOnClickIgnoredFirst);
	WndProcRegisterOne(D2gfxWindowGetHandle(), 0, WM_LBUTTONDOWN, ScreenOnClickIgnoredSecond);
	WndProcRegisterOne(D2gfxWindowGetHandle(), 0, WM_LBUTTONDOWN, ScreenOnClickIgnoredThird);
	ClientPump(ScreenDrawEmptyFrame);
	CreateFree();
	return TRUE;
}
