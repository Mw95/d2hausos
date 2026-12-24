#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\DEBUG\\ClientSpotTiming.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

int __fastcall CreateRunDialog(void)
{
	CreateInit();
	ShowCursor(TRUE);
	DialogBoxParamA(sghDllInst, MAKEINTRESOURCEA(104), D2GfxWindowGetHandle(), CreateDlgProc, 0);
	ShowCursor(FALSE);
	CreateFree();
	return 2;
}
