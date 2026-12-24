#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Multi\\Src\\D2MultiMisc.cpp"
#include "D2Multi.h"

static HINSTANCE sghInstance = 0;
static DWORD PLACEHOLDER_UnreferencedData_10028934[1] = {0};	/* STAND-IN: unread data of the original */

static _STDINT sgtInterface =
	{
		ChatDlgRun,
};

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	if (StrGetUseLanguage() == 9)
	{
		gatControls[148].nY = 101;
		gatControls[94].nY = 98;
		gatControls[102].nY = 98;
		gatControls[57].nY = 101;
		gatControls[58].nY = 130;
		gatControls[59].nY = 182;
		gatControls[65].nY = 96;
		gatControls[66].nY = 129;
		gatControls[67].nY = 183;
		gatControls[68].nY = 238;
		gatControls[69].nY = 301;
		gatControls[70].nY = 337;
		gatControls[71].nY = 337;
		gatControls[83].nY = 375;
		gatControls[84].nY = 375;
		gatControls[85].nY = 375;
		gatControls[43].nY = 96;
		gatControls[44].nY = 116;
		gatControls[45].nY = 116;
		gatControls[46].nY = 205;
	}
	sghInstance = hInstance;
	return TRUE;
}

_STDINT *__cdecl QueryInterface(void)
{
	return &sgtInterface;
}

extern const char *const gpszD2MultiModuleName = "D2Multi";
