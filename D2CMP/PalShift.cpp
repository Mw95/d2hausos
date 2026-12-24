/* The statement logic of PalShiftLoadClass follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2CMP\\SRC\\PalShift.cpp"
#include "D2Cmp.h"
#include "Macros.h"

#define NUM_ICLASSES 9
#define NUM_ITRANSFORMS 21

static BYTE sgabItemTransforms[NUM_ICLASSES][5 * NUM_ITRANSFORMS][256];

static void __fastcall PalShiftLoadClass(const char *pszName, int eClass);

void __fastcall D2CMPPalShiftLoad(void)
{
	PalShiftLoadClass("grey", 1);
	PalShiftLoadClass("grey2", 2);
	PalShiftLoadClass("gold", 3);
	PalShiftLoadClass("brown", 4);
	PalShiftLoadClass("greybrown", 5);
	PalShiftLoadClass("invgrey", 6);
	PalShiftLoadClass("invgrey2", 7);
	PalShiftLoadClass("invgreybrown", 8);
}

#pragma optimize("", off)
static void __fastcall PalShiftLoadClass(const char *pszName, int eClass)
{
	char szPath[256];
	DWORD dwSize;
	HANDLE hFile;

	strcpy(szPath, "Data\\Global\\Items\\Palette\\");
	strcat(szPath, pszName);
	strcat(szPath, ".dat");
	dwSize = NUM_ITRANSFORMS * 256;
	if (!ArchiveOpenFile(NULL, szPath, &hFile, TRUE))
	{
#line 57
		D2WARN(0);
		memset(sgabItemTransforms[eClass], 0, dwSize);
	}
	else
	{
		ArchiveReadFile(NULL, hFile, sgabItemTransforms[eClass], dwSize);
		ArchiveCloseFile(NULL, hFile);
	}
}

#pragma optimize("", on)

static int sgnPalShiftLevel = 1;

void WINAPI D2CMPPalShiftSetLevel(int nLevel)
{
	if (nLevel > 0 && nLevel <= 5)
		sgnPalShiftLevel = nLevel;
}

BYTE *WINAPI D2CMPPalShiftGetTransform(int eClass, int eTransform)
{
	if (eClass >= NUM_ICLASSES || eTransform >= NUM_ITRANSFORMS)
		return NULL;
	if (!eClass || (eClass > 2 && eClass <= 4))
		return NULL;
	return sgabItemTransforms[eClass][eTransform];
}
