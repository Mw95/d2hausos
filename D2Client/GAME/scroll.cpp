#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\GAME\\scroll.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"

DWORD sgdw100f836c = 64;
DWORD sgdw100f8370 = 1;
int sgnScrollY = 0;
int sgnScrollX = 0;
int sgn101348a4 = 0;
int sgn101348a8 = 0;
int sgnScrollSplit = 0;

struct SCROLLTILENODE
{
 	int			nX;
 	int			nY;
 	BYTE		unobserved_08[24];
 	struct SCROLLTILENODE	*ptNext;
};

void __fastcall ScrollDrawSquare(int nX, int nY, DWORD dwArg);
static void __fastcall ScrollDrawLogicValues(GAMEROOM *hRoom, int nLogic);
static void __fastcall ScrollDrawWallsAndLogic(GAMEROOM *hRoom, int nLogic);

void __fastcall SCmdSetUnusedDword(DWORD dwValue)
{
	sgdw100f836c = dwValue;
}

DWORD __fastcall SCmdGetUnusedDword(void)
{
	return sgdw100f836c;
}

void __fastcall ScrollSetUnusedValue(DWORD dwValue)
{
	sgdw100f8370 = dwValue;
}

DWORD __fastcall ScrollGetUnusedValue(void)
{
	return sgdw100f8370;
}

int __fastcall ScrollGetSplit(void)
{
	return sgnScrollSplit;
}

void __fastcall ScrollSetSplit(int nSplit)
{
	if (nSplit == 0)
		ViewSetRect(sgdwView, 0, 0, 640, 440);
	else if (nSplit == -160)
		ViewSetRect(sgdwView, nSplit, 0, 480, 440);
	else if (nSplit == 160)
		ViewSetRect(sgdwView, nSplit, 0, 800, 440);
	else if (nSplit == 1)
		ViewSetRect(sgdwView, 0, 0, 640, 440);
	else
	{
#line 95
		D2FATAL("Setting scroll window mode");
	}
	if (nSplit == 1)
	{
		GameButtonsClear();
		sgnScrollSplit = nSplit;
		D2GfxSetBlitParam(nSplit);
		return;
	}
	sgnScrollSplit = nSplit;
	D2GfxSetBlitParam(nSplit);
}

int __fastcall ScrollGetX(void)
{
	return sgnScrollX;
}

int __fastcall ScrollGetY(void)
{
	return sgnScrollY;
}

int __fastcall ScrollGetOffsetX(void)
{
	return sgnScrollX - sgnScrollSplit;
}

int __fastcall ScrollGetOffsetY(void)
{
	return sgnScrollY - 8;
}

void __fastcall ScrollSetPosition(int nX, int nY)
{
	sgnScrollX = nX;
	sgnScrollY = nY;
}

void __fastcall ScrollCalcGamePosition(int *pnX, int *pnY)
{
	int nX, nY;

	nX = *pnX;
	nY = *pnY;
	if (D2GfxGetPerspective())
	{
		nY += nY / -40;
		nX += (40 - nY / 4) * (nX - 320) / 320;
	}
	nX += sgnScrollX - sgnScrollSplit;
	nY += sgnScrollY;
	D2CommonEnvScreenToTilePair(&nX, &nY);
	*pnX = nX;
	*pnY = nY;
}

void __fastcall ScrollStubFirst(void)
{
}

void __fastcall ScrollStubSecond(void)
{
}

void __fastcall ScrollDrawRoomUnits(GAMEROOM *hRoom)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	UNIT *ptUnit;
	SCROLLTILENODE *ptNode;
	int nX, nY, nToX, nToY;
	DWORD i;

	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptUnit = hRoom->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			nX = (int)D2CommonUnitGetScreenX(ptUnit) - sgnScrollX;
			nY = (int)D2CommonUnitGetScreenY(ptUnit) - sgnScrollY;
			D2gfxScaleFillSpan(nX, nY, nX + 4, nY + 4, 255, 5);
			if (ptUnit->eType != 5)
				continue;
			for (ptNode = (SCROLLTILENODE *)ptUnit->uGfx.hGFX; ptNode; ptNode = ptNode->ptNext)
			{
				D2gfxScaleDrawLine(((int)D2CommonUnitGetScreenX(ptUnit) - sgnScrollX), ((int)D2CommonUnitGetScreenY(ptUnit) - sgnScrollY), ptNode->nX - sgnScrollX, ptNode->nY - sgnScrollY, 255, 255);
			}
		}
	}
}

void __fastcall ScrollDrawSquare(int nX, int nY, DWORD dwArg)
{
	RECT tRect;

	tRect.left = nX - sgnScrollX - 16;
	tRect.right = nX - sgnScrollX + 16;
	tRect.top = nY - sgnScrollY;
	tRect.bottom = nY - sgnScrollY + 16;
	D2gfxScaleDrawDiamond(&tRect, dwArg);
}

static void ScrollDrawWarp(UNIT *ptUnit)
{
	DWORD hPathRoom;
	LVLWARPTXT *ptWarp;
	int nX, nY;
	int nLeft, nTop, nRight, nBottom;

	hPathRoom = D2CommonUnitGetPathRoom(ptUnit);
	ptWarp = (LVLWARPTXT *)D2CommonDungeonRoomGetUnitWarpDef(hPathRoom, ptUnit);
	if (!ptWarp)
		return;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	D2CommonDungeonCalcSubtileToScreen(&nX, &nY);
	nLeft = ptWarp->SelectX - sgnScrollX + nX;
	nTop = ptWarp->SelectY - sgnScrollY + nY;
	nRight = ptWarp->SelectDX + nLeft;
	nBottom = ptWarp->SelectDY + nTop;
	D2gfxScaleDrawLine(nLeft, nTop, nLeft, nBottom, 255, 255);
	D2gfxScaleDrawLine(nLeft, nTop, nRight, nTop, 255, 255);
	D2gfxScaleDrawLine(nLeft, nBottom, nRight, nBottom, 255, 255);
	D2gfxScaleDrawLine(nRight, nTop, nRight, nBottom, 255, 255);
	nX++;
	ScrollDrawSquare(nX, nY, 255);
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	nX += ptWarp->ExitWalkX;
	nY += ptWarp->ExitWalkY;
	D2CommonDungeonCalcSubtileToScreen(&nX, &nY);
	nX++;
	ScrollDrawSquare(nX, nY, 45);
}

void __fastcall ScrollDrawWarps(void)
{
	GAMEROOM *hRoom;
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	UNIT *ptUnit;
	DWORD i;

	hRoom = (GAMEROOM *)UnitGetControlRoom();
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptUnit = hRoom->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			if (ptUnit->eType == 5)
				ScrollDrawWarp(ptUnit);
		}
	}
}

void __fastcall ScrollUpdatePosition(void)
{
	UNIT *ptUnit;
	int nX, nY;
	int nShakeX, nShakeY;

	sgn101348a8 = -160;
	sgn101348a4 = 640;
	switch (sgnScrollSplit)
	{
	case -160:
		sgn101348a4 = 320;
		break;
	case 1:
		sgn101348a8 = 0;
		sgn101348a4 = 0;
		break;
	case 160:
		sgn101348a8 = sgnScrollSplit;
		break;
	}
	ptUnit = UnitGetPlayer();
	nX = D2CommonUnitGetScreenX(ptUnit);
	nY = D2CommonUnitGetScreenY(ptUnit);
	sgnScrollX = nX - 320;
	sgnScrollY = nY - 224;
	if (ViewGetShake(&nShakeX, &nShakeY))
	{
		sgnScrollX += nShakeX;
		sgnScrollY += nShakeY;
	}
}

void __fastcall ScrollDrawRoomLogic(void)
{
	UNIT *ptUnit;
	GAMEROOM *hRoom;
	int nX, nY;
	int nLogic;

	if (D2GfxGetDisplayType() == 3)
		return;
	ptUnit = UnitGetControlUnit();
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(ptUnit);
	nLogic = D2CommonDungeonGetLogicValue(hRoom, nX, nY);
	D2gfxScaleDrawText(10, 55, "Logical Room->%d", nLogic);
	ScrollDrawLogicValues(hRoom, nLogic);
	ScrollDrawWallsAndLogic(hRoom, nLogic);
}

static void __fastcall ScrollDrawLogicValues(GAMEROOM *hRoom, int nLogic)
{
	GAMERECT atCoords[2];
	int nX, nY;
	int nAtX, nAtY;
	int nValue;

	D2CommonDungeonRoomCopyRects(hRoom, atCoords);
	for (nY = atCoords[0].nY + 2; nY < atCoords[0].nHeight + atCoords[0].nY + 5; nY += 5)
	{
		for (nX = atCoords[0].nX + 3; nX < atCoords[0].nWidth + atCoords[0].nX + 5; nX += 5)
		{
			nValue = D2CommonDungeonGetLogicValue(hRoom, nX, nY);
			nAtX = nX;
			nAtY = nY;
			D2CommonDungeonCalcSubtileToScreen(&nAtX, &nAtY);
			ScrollDrawSquare(nAtX, nAtY, 70);
			nAtX += -7 - sgnScrollX;
			nAtY -= sgnScrollY;
			D2gfxScaleDrawText(nAtX, nAtY, "%d", nValue);
		}
	}
}

static void __fastcall ScrollDrawWallsAndLogic(GAMEROOM *hRoom, int nLogic)
{
	GAMERECT atCoords[2];
	DRLGTILE *ptWallTiles;
	DWORD nWallTiles;
	DRLGLOGICNODE *ptNode;
	DWORD i;

	ptWallTiles = (DRLGTILE *)D2CommonDungeonRoomGetFirstTileArray(hRoom, &nWallTiles);
#line 706
	D2ASSERT(ptWallTiles || ! nWallTiles);
	D2CommonDungeonRoomCopyRects(hRoom, atCoords);
	for (i = 0; i < nWallTiles; i++, ptWallTiles++)
	{
		int nX, nY;

		if (!ptWallTiles->ptLogicNode)
			continue;
		nX = (ptWallTiles->nX + atCoords[1].nX) * 5 + 3;
		nY = (ptWallTiles->nY + atCoords[1].nY) * 5 + 3;
		D2CommonDungeonCalcSubtileToScreen(&nX, &nY);
		if (ptWallTiles->nOrientation == 15)
			continue;
		if ((ptWallTiles->dwFlags & 114688) != 16384)
			continue;
		if (D2CMPTileGetFlags(ptWallTiles->pTile) & 4)
			ScrollDrawSquare(nX + 32, nY, 120);
		else if (ptWallTiles->dwFlags & 2048)
			ScrollDrawSquare(nX + 16, nY + 8, 120);
		else
			ScrollDrawSquare(nX, nY, 255);
		nX += -7 - sgnScrollX;
		nY -= sgnScrollY;
		D2gfxScaleDrawText(nX, nY, "%d", ptWallTiles->ptLogicNode->nLogic);
	}
	if (hRoom != (GAMEROOM *)UnitGetControlRoom())
		return;
	for (ptNode = (DRLGLOGICNODE *)D2CommonDungeonRoomGetLogicList(hRoom); ptNode; ptNode = ptNode->ptNext)
	{
		int anX[4], anY[4];

		anX[0] = anX[1] = ptNode->nLeft;
		anX[2] = anX[3] = ptNode->nRight;
		anY[0] = anY[2] = ptNode->nTop;
		anY[1] = anY[3] = ptNode->nBottom;
		for (i = 0; i < 4; i++)
		{
			D2CommonDungeonCalcTileToScreen(&anX[i], &anY[i]);
			anX[i] -= sgnScrollX;
			anY[i] -= sgnScrollY;
		}
		if (hRoom == (GAMEROOM *)UnitGetControlRoom())
		{
			D2gfxScaleDrawLine(anX[0], anY[0], anX[0], anY[0] + 16, 120, 255);
			D2gfxScaleDrawLine(anX[1], anY[1], anX[1] + 16, anY[1], 120, 255);
			D2gfxScaleDrawLine(anX[2], anY[2], anX[2] - 16, anY[2], 120, 255);
			D2gfxScaleDrawLine(anX[3], anY[3], anX[3], anY[3] - 16, 120, 255);
		}
		D2gfxScaleDrawLine(anX[0], anY[0], anX[1], anY[1], 120, 255);
		D2gfxScaleDrawLine(anX[0], anY[0], anX[2], anY[2], 120, 255);
		D2gfxScaleDrawLine(anX[1], anY[1], anX[3], anY[3], 120, 255);
		D2gfxScaleDrawLine(anX[2], anY[2], anX[3], anY[3], 120, 255);
	}
}

static void __fastcall sDeadReferences(void)
{
	ScrollDrawLogicValues(0, 0);
	ScrollDrawWallsAndLogic(0, 0);
}
