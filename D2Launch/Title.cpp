#include "D2Launch.h"

void __fastcall MainMenusBackground(void)
{
	MainMenusClear();
	MainMenusCreateChild(8);
	MainMenusCreateChild(6);
	MainMenusCreateChild(7);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusAdjustLayout();
}
