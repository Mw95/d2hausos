#include "D2Client.h"

static DWORD sgdwCoverEndTick = 0;

void __fastcall DWallStartCover(void)
{
	sgdwCoverEndTick = GetTickCount() + 500;
}

void __fastcall DWallDrawCover(void)
{
	DWORD dwTick;
	DWORD dwLeft;
	int nLeft, nRight, nBottom;

	if (!sgdwCoverEndTick)
		return;
	dwTick = GetTickCount();
	if (dwTick > sgdwCoverEndTick)
	{
		sgdwCoverEndTick = 0;
		return;
	}
	dwLeft = sgdwCoverEndTick - dwTick;
	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	switch (ScrollGetSplit())
	{
	case 1:
		nRight -= gnScreenWidth / 2;
		break;
	case 2:
		nLeft = gnScreenWidth / 2;
		break;
	}
	D2GfxScaleFillSpanSelect(nLeft, 0, nRight, nBottom, 0, (int)((dwLeft << 8) - dwLeft) / 500);
}

void __fastcall DWallStopCover(void)
{
	sgdwCoverEndTick = 0;
}
