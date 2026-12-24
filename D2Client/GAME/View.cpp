/* The statement logic of ViewDrawStars follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\View.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"

int sganNightStarPosY[256];
int sganNightStarPosX[256];
static DWORD sgdwTremorEndTick;
static DWORD sgdwShakeRiseTime;
int sgnShakeOffsetY;
DWORD sgdwScreenShakeSound;
DWORD sgdwScaleMode;
int sganCloudX[10];
BYTE sgaabDrawLight[49][256];
DWORD sgdwScreenShakeBegin;
D2SEED sgtViewCloudSeed = {0};
int sganViewCloudY[10] = {0};
DWORD sgdwStarMoveTick = 0;
D2SEED sgtViewSeed = {0};
BYTE sgabViewStarGrey[256] = {0};
static DWORD sgdwShakeLast = 0;
int sganViewStarSpeed[256] = {0};
int sganViewCloudSpeed[10] = {0};
BYTE sgabViewGrey[8] = {0};
DWORD sgdwLastDrawFrame = 0;
int sgnShakeAmplitude = 0;
int sgnShakeOffsetX = 0;
BYTE **sgpGouraudTblX = 0;
BYTE *sgpGouraudTblY = 0;
BYTE *sgpGouraudTblXVal = 0;
BYTE sgb3e4cUnused[4] = {0};
BYTE **gpSubtileGouraudTbl = 0;
BYTE *gpTileGouraudTbl = 0;
HCELFILE sghViewSummit = 0;
HCELFILE sghViewCloud = 0;
BOOL sgfStarsMade = 0;
BYTE sgbCloudsMade = 0;
int sgnViewSummitScroll = 0;
BYTE sgbSummitStartSet = 0;
BOOL sgfDrawLightMap = 0;
static D2SEED *sgptViewSeed = &sgtViewSeed;
static D2SEED *sgptViewCloudSeed = &sgtViewCloudSeed;

void __fastcall ViewMakeStar(int nStar, BOOL fRight);
static __inline void __fastcall ViewDrawSummit(UNIT *ptPlayer);
void __fastcall ViewToggleDrawSwitch(void);
static void __fastcall ViewUpdateShakeSound(int nShake);

void __fastcall ViewInitGouraudTables(void)
{
	BYTE **ppbTblX, **ppbSubtile;
	BYTE *pbTblY, *pbTblXVal, *pbTile;
	BYTE **ppbEntry;
	BYTE *pbEntry;
	DWORD nFrom, nTo;
	int nValue, nStep;
	int i;
	BYTE bLight;

#line 202
	D2ASSERT(!sgpGouraudTblX);
	D2ASSERT(!sgpGouraudTblY);
	D2ASSERT(!sgpGouraudTblXVal);
	D2ASSERT(!gpSubtileGouraudTbl);
	D2ASSERT(!gpTileGouraudTbl);
	D2WinPaletteCopyPL2Tables((BYTE *)sgaabDrawLight);
	ppbTblX = (BYTE **)MemAllocPages(36864);
	ppbEntry = ppbTblX;
	for (nFrom = 0; nFrom < 32; nFrom++)
	{
		for (nTo = 0; nTo < 32; nTo++)
		{
			nValue = (int)(nFrom * 65536);
			nStep = (int)((nTo - nFrom) * 65536) / 8;
			for (i = 8; i != 0; i--)
			{
				bLight = (BYTE)(nValue / 65536);
				*ppbEntry++ = sgaabDrawLight[bLight];
				nValue += nStep;
			}
			*ppbEntry++ = sgaabDrawLight[bLight];
		}
	}
	sgpGouraudTblX = ppbTblX;
	pbTblY = (BYTE *)MemAllocPages(16387);
	pbEntry = pbTblY;
	for (nFrom = 0; nFrom < 32; nFrom++)
	{
		for (nTo = 0; nTo < 32; nTo++)
		{
			nValue = (int)(nFrom * 65536);
			nStep = (int)((nTo - nFrom) * 65536) / 16;
			for (i = 16; i != 0; i--)
			{
				*pbEntry++ = (BYTE)(nValue / 65536);
				nValue += nStep;
			}
		}
	}
	sgpGouraudTblY = pbTblY;
	pbTblXVal = (BYTE *)MemAllocPages(32771);
	pbEntry = pbTblXVal;
	for (nFrom = 0; nFrom < 32; nFrom++)
	{
		for (nTo = 0; nTo < 32; nTo++)
		{
			nValue = (int)(nFrom * 65536);
			nStep = (int)((nTo - nFrom) * 65536) / 32;
			for (i = 32; i != 0; i--)
			{
				*pbEntry++ = (BYTE)(nValue / 65536);
				nValue += nStep;
			}
		}
	}
	sgpGouraudTblXVal = pbTblXVal;
	ppbSubtile = (BYTE **)MemAllocPages(131072);
	ppbEntry = ppbSubtile;
	for (nFrom = 0; nFrom < 32; nFrom++)
	{
		for (nTo = 0; nTo < 32; nTo++)
		{
			nValue = (int)(nFrom * 65536);
			nStep = (int)((nTo - nFrom) * 65536) / 32;
			for (i = 32; i != 0; i--)
			{
				bLight = (BYTE)(nValue / 65536);
				*ppbEntry++ = sgaabDrawLight[bLight];
				nValue += nStep;
			}
		}
	}
	gpSubtileGouraudTbl = ppbSubtile;
	pbTile = (BYTE *)MemAllocPages(40963);
	pbEntry = pbTile;
	for (nFrom = 0; nFrom < 32; nFrom++)
	{
		for (nTo = 0; nTo < 32; nTo++)
		{
			nStep = (int)((nTo - nFrom) * 65536) / 40;
			nValue = (int)(nFrom * 65536);
			for (i = 40; i != 0; i--)
			{
				*pbEntry++ = (BYTE)(nValue / 65536);
				nValue += nStep;
			}
		}
	}
	gpTileGouraudTbl = pbTile;
}

static void ViewFreeSummit(void)
{
	if (sghViewSummit != NULL)
	{
		ArchiveFreeCel(sghViewSummit);
		sghViewSummit = NULL;
	}
	if (sghViewCloud != NULL)
	{
		ArchiveFreeCel(sghViewCloud);
		sghViewCloud = NULL;
	}
}

void __fastcall ViewFreeGouraudTables(void)
{
	if (sgpGouraudTblX == NULL)
		return;
#line 251
	D2ASSERT(sgpGouraudTblY);
	D2ASSERT(sgpGouraudTblXVal);
	D2ASSERT(gpSubtileGouraudTbl);
	D2ASSERT(gpTileGouraudTbl);
	MemFreePages(sgpGouraudTblX);
	if (sgpGouraudTblY != NULL)
		MemFreePages(sgpGouraudTblY);
	if (sgpGouraudTblXVal != NULL)
		MemFreePages(sgpGouraudTblXVal);
	if (gpSubtileGouraudTbl != NULL)
		MemFreePages(gpSubtileGouraudTbl);
	if (gpTileGouraudTbl != NULL)
		MemFreePages(gpTileGouraudTbl);
	sgpGouraudTblX = NULL;
	sgpGouraudTblY = NULL;
	sgpGouraudTblXVal = NULL;
	gpSubtileGouraudTbl = NULL;
	gpTileGouraudTbl = NULL;
	sgdwScreenShakeSound = 0;
	ViewFreeSummit();
}

DWORD __fastcall ViewCreate(void)
{
	CLIENTVIEW *hView;

#line 281
	D2ASSERT(sgpGouraudTblX);
	D2ASSERT(sgpGouraudTblY);
	D2ASSERT(sgpGouraudTblXVal);
#line 285
	hView = (CLIENTVIEW *)D2ALLOC2(sizeof(CLIENTVIEW));
	SetRect(&hView->tRect, 0, 0, 0, 0);
	hView->dwFlags = 0;
	hView->pGouraudTblX = sgpGouraudTblX;
	hView->pGouraudTblY = sgpGouraudTblY;
	hView->pGouraudTblXVal = sgpGouraudTblXVal;
	DFloorResetEnvFrames();
	Wall2InitCells(hView);
	hView->dwFlags |= 1;
	sgdwLastDrawFrame = 0;
	return (DWORD)hView;
}

void __fastcall ViewDestroy(DWORD hView)
{
	Wall2FreeCells((CLIENTVIEW *)hView);
#line 321
	D2FREE2((void *)hView);
}

void __fastcall ViewSetChanged(DWORD hView)
{
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewSetRect(DWORD hView, int nLeft, int nTop, int nRight, int nBottom)
{
	BOOL fPerspective;

	if (hView == NULL)
		return;
	SetRect(&((CLIENTVIEW *)hView)->tRect, nLeft, nTop, nRight, nBottom);
	fPerspective = D2GfxGetPerspective();
	SetRect(&((CLIENTVIEW *)hView)->tRect2New, -80, -80, gnScreenWidth + 80, gnScreenHeight - 47);
	if (fPerspective != FALSE)
	{
		((CLIENTVIEW *)hView)->tRect2New.top -= 30;
		((CLIENTVIEW *)hView)->tRect2New.left -= 45;
		((CLIENTVIEW *)hView)->tRect2New.right += 30;
	}
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewGetRect(DWORD hView, int *pnLeft, int *pnTop, int *pnRight, int *pnBottom)
{
	*pnLeft = ((CLIENTVIEW *)hView)->tRect.left;
	*pnTop = ((CLIENTVIEW *)hView)->tRect.top;
	*pnRight = ((CLIENTVIEW *)hView)->tRect.right;
	*pnBottom = ((CLIENTVIEW *)hView)->tRect.bottom;
}

void __fastcall ViewSetPosition(DWORD hView, int nX, int nY)
{
	if (((CLIENTVIEW *)hView)->nX == nX && ((CLIENTVIEW *)hView)->nY == nY)
		return;
	((CLIENTVIEW *)hView)->nY = nY;
	((CLIENTVIEW *)hView)->nX = nX;
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewGetPosition(DWORD hView, int *pnX, int *pnY)
{
	*pnX = ((CLIENTVIEW *)hView)->nX;
	*pnY = ((CLIENTVIEW *)hView)->nY;
}

void __fastcall ViewCalcGamePosition(DWORD hView, int nX, int nY, int *plGameX, int *plGameY)
{
#line 461
	D2ASSERT(hView);
	D2ASSERT(plGameX);
	D2ASSERT(plGameY);
	EnvComputeTileBoundsPair(((CLIENTVIEW *)hView)->nX + nX, ((CLIENTVIEW *)hView)->nY + nY, plGameX, plGameY);
}

void __fastcall ViewUpdate(DWORD hView, DWORD dwArg)
{
#line 477
	D2ASSERT(hView);
	if (!((CLIENTVIEW *)hView)->tRect.right && !((CLIENTVIEW *)hView)->tRect.bottom)
		return;
	if (ScrollGetSplit() != 3)
		Wall2BuildCells((CLIENTVIEW *)hView, dwArg);
	((CLIENTVIEW *)hView)->dwFlags &= ~1u;
}

static __inline int ViewSeedBits(D2SEED *ptSeed, int nRange)
{
	DWORD dwRoll;

	dwRoll = ClientSeedNext(ptSeed);
	return (nRange - 1) & dwRoll;
}
static void ViewDrawStars(void)
{
	DWORD dwTick;
	int nRed, nGreen, nBlue;
	int nGrey;
	int i;
	D2SEED *ptSeed;

	if (sgfStarsMade == FALSE)
	{
		SeedInit(sgptViewSeed);
		SeedSet(sgptViewSeed, SeedInvent(sgdwScreenShakeBegin));
		for (i = 0; i < 8; i++)
		{
			nGrey = i * 128 / 7 + 128;
			ptSeed = sgptViewSeed;
			nRed = ViewSeedBits(ptSeed, 64) + nGrey - 32;
			if (nRed > 255)
				nRed = 255;
			ptSeed = sgptViewSeed;
			nGreen = ViewSeedBits(ptSeed, 64) + nGrey - 32;
			if (nGreen > 255)
				nGreen = 255;
			ptSeed = sgptViewSeed;
			nBlue = ViewSeedBits(ptSeed, 64) + nGrey - 32;
			if (nBlue > 255)
				nBlue = 255;
			sgabViewGrey[i] = D2WinPaletteGetColor(nRed, nGreen, nBlue);
		}
		for (i = 0; i < 256; i++)
			ViewMakeStar(i, FALSE);
		sgfStarsMade = TRUE;
	}
	for (i = 0; i < 256; i++)
		D2GfxScaleDrawLine(sganNightStarPosX[i], sganNightStarPosY[i], sganNightStarPosX[i], sganNightStarPosY[i], sgabViewStarGrey[i], 255);
	dwTick = GetTickCount();
	if (dwTick - sgdwStarMoveTick > 40)
	{
		for (i = 0; i < 256; i++)
		{
			sganNightStarPosX[i] += sganViewStarSpeed[i];
			if (sganNightStarPosX[i] < 0)
				ViewMakeStar(i, TRUE);
		}
		sgdwStarMoveTick = dwTick;
	}
}

void __fastcall ViewDrawWorld(DWORD hView)
{
	CLIENTVIEW *ptView = (CLIENTVIEW *)hView;
	UNIT *ptUnit;
	UNIT *ptPlayer;
	GAMEROOM *hRoom;
	DWORD dwFrame;
	int nX, nY;

	if (ptView->tRect.right == 0 && ptView->tRect.bottom == 0)
		return;
	D2GfxScaleApply();
	sgdwScaleMode = D2GfxScaleGet();
	if (D2GfxGetPerspective() != FALSE)
	{
		ptUnit = UnitGetPlayer();
		nX = UnitGetXFixed(ptUnit);
		nY = UnitGetYFixed(ptUnit);
		int nShakeX = 0;
		int nShakeY = 0;
		if (sgnShakeAmplitude != 0)
		{
			nShakeX = sgnShakeOffsetX << 16;
			nShakeY = sgnShakeOffsetY << 16;
			EnvScreenToTilePair(&nShakeX, &nShakeY);
			nX += nShakeX;
			nY += nShakeY;
		}
		D2GfxScaleSetPerspectiveCenter(nX, nY);
	}
	dwFrame = GameGetFrame();
	if (dwFrame > sgdwLastDrawFrame)
	{
		sgdwLastDrawFrame = dwFrame;
		DLightMapUpdate();
	}
	DWallUpdateFrameLight();
	ptPlayer = UnitGetPlayer();
	hRoom = UnitGetPathRoom(ptPlayer);
	if (DungeonRoomGetLevelId(hRoom) == 74)
		ViewDrawStars();
	if (DungeonRoomGetLevelId(hRoom) == 120)
	{
		ViewDrawSummit(ptPlayer);
	}
	else
	{
		ViewFreeSummit();
	}
	if (ptView->tFrame.dwFlags & gdwBitMasks[0])
		DWallDrawBeforeFloor(hView);
	DFloorDrawRooms(hView);
	EnvDrawSplashesAndBubbles();
	if (ptView->tFrame.dwFlags & gdwBitMasks[3])
		DWallDrawUnitsAndShadows(hView);
	DWallDrawWallsAndUnits(hView);
	if (ptView->tFrame.dwFlags & gdwBitMasks[1])
		DFloorDrawTilesAbove(hView);
	if (sgfDrawLightMap != FALSE)
		DLightMapHandToRenderer();
	D2GfxScaleReset();
	EnvDrawWeather();
	DWallDrawCover();
}

void __fastcall ViewMakeStar(int nStar, BOOL fRight)
{
	int nX;
	int nSpeed;

	if (fRight != FALSE)
	{
		nX = (ClientSeedNext(sgptViewSeed) & 7) + gnViewWidth - 1;
		sganNightStarPosX[nStar] = nX;
	}
	else
	{
		nX = ClientSeedRand(sgptViewSeed, gnViewWidth);
		sganNightStarPosX[nStar] = nX;
	}
	sganNightStarPosY[nStar] = ClientSeedRand(sgptViewSeed, gnVisibleHeight);
	nSpeed = ClientSeedRand(sgptViewSeed, 5);
	sganViewStarSpeed[nStar] = -1 - nSpeed;
	sgabViewStarGrey[nStar] = sgabViewGrey[ClientSeedRand(sgptViewSeed, 8) & 255];
}

static __inline void __fastcall ViewDrawSummit(UNIT *ptPlayer)
{
	D2CELCONTEXT tCel;
	char szFile[260];
	int nPixel, nTile, nX;
	int i;

	if (sgfLeave != FALSE)
		return;
	static int nScrollStart = UnitGetScreenX(ptPlayer);
	if (sgbSummitStartSet == 0)
	{
		sgbSummitStartSet = TRUE;
		nScrollStart = 10063;
	}
	sgnViewSummitScroll = UnitGetScreenX(ptPlayer) - nScrollStart;
	nPixel = sgnViewSummitScroll / 8;
	nX = nPixel % 256;
	nTile = nPixel / 256 % 4;
	while (nTile < 0)
		nTile += 4;
	nTile %= 4;
	nX = -nX;
	if (sghViewSummit == NULL)
	{
		strcpy(szFile, "data\\global\\ui\\summit01");
		sghViewSummit = ArchiveLoadCel(szFile, 0);
	}
	if (sghViewCloud == NULL)
	{
		strcpy(szFile, "data\\global\\ui\\cloud01");
		sghViewCloud = ArchiveLoadCel(szFile, 0);
	}
	memset(&tCel, 0, sizeof(tCel));
	if (sghViewSummit != NULL)
	{
		tCel.hCelFile = sghViewSummit;
		tCel.dwFrame = nTile;
		D2GfxScaleDrawCel(&tCel, nX, 256, -1, 5, 0);
		tCel.dwFrame = (nTile + 1) % 4;
		D2GfxScaleDrawCel(&tCel, nX + 256, 256, -1, 5, 0);
		tCel.dwFrame = (nTile + 2) % 4;
		D2GfxScaleDrawCel(&tCel, nX + 512, 256, -1, 5, 0);
		tCel.dwFrame = (nTile + 3) % 4;
		D2GfxScaleDrawCel(&tCel, nX + 768, 256, -1, 5, 0);
		if (nX > 0)
		{
			tCel.dwFrame = (nTile + 3) % 4;
			D2GfxScaleDrawCel(&tCel, nX - 256, 256, -1, 5, 0);
		}
		tCel.dwFrame = nTile + 4;
		D2GfxScaleDrawCel(&tCel, nX, 512, -1, 5, 0);
		tCel.dwFrame = (nTile + 1) % 4 + 4;
		D2GfxScaleDrawCel(&tCel, nX + 256, 512, -1, 5, 0);
		tCel.dwFrame = (nTile + 2) % 4 + 4;
		D2GfxScaleDrawCel(&tCel, nX + 512, 512, -1, 5, 0);
		tCel.dwFrame = (nTile + 3) % 4 + 4;
		D2GfxScaleDrawCel(&tCel, nX + 768, 512, -1, 5, 0);
		if (nX > 0)
		{
			tCel.dwFrame = (nTile + 3) % 4 + 4;
			D2GfxScaleDrawCel(&tCel, nX - 256, 512, -1, 5, 0);
		}
		if (D2GfxGetResolution() == 2)
		{
			tCel.dwFrame = nTile + 8;
			D2GfxScaleDrawCel(&tCel, nX, 768, -1, 5, 0);
			tCel.dwFrame = (nTile + 1) % 4 + 8;
			D2GfxScaleDrawCel(&tCel, nX + 256, 768, -1, 5, 0);
			tCel.dwFrame = (nTile + 2) % 4 + 8;
			D2GfxScaleDrawCel(&tCel, nX + 512, 768, -1, 5, 0);
			tCel.dwFrame = (nTile + 3) % 4 + 8;
			D2GfxScaleDrawCel(&tCel, nX + 768, 768, -1, 5, 0);
			if (nX > 0)
			{
				tCel.dwFrame = (nTile + 3) % 4 + 8;
				D2GfxScaleDrawCel(&tCel, nX - 256, 768, -1, 5, 0);
			}
		}
	}
	if (sghViewCloud != NULL)
	{
		if (sgbCloudsMade == 0)
		{
			SeedInit(sgptViewCloudSeed);
			SeedSet(sgptViewCloudSeed, SeedInvent(GetTickCount()));
			for (i = 0; i < 10; i++)
			{
				sganCloudX[i] = ClientSeedRand(sgptViewCloudSeed, gnViewWidth * 16);
				sganViewCloudY[i] = ClientSeedRand(sgptViewCloudSeed, 250);
				sganViewCloudSpeed[i] = ClientSeedRand(sgptViewCloudSeed, 16) + 8;
			}
			sgbCloudsMade = TRUE;
		}
		for (i = 0; i < 10; i++)
		{
			sganCloudX[i] += sganViewCloudSpeed[i];
			if (sganCloudX[i] > (gnViewWidth + 368) * 16)
			{
				sganCloudX[i] = -5888;
				sganViewCloudY[i] = ClientSeedRand(sgptViewCloudSeed, 300);
			}
		}
		for (i = 0; i < 10; i++)
		{
			tCel.hCelFile = sghViewCloud;
			nX = sganCloudX[i] / 16;
			tCel.dwFrame = 0;
			D2GfxScaleDrawCel(&tCel, nX, sganViewCloudY[i], 3722304989, 3, 0);
			tCel.dwFrame = 1;
			D2GfxScaleDrawCel(&tCel, nX + 256, sganViewCloudY[i], 3722304989, 3, 0);
		}
	}
}

void __fastcall ViewToggleDrawSwitch(void)
{
	sgfDrawLightMap = !sgfDrawLightMap;
}

void __fastcall ViewApplyShake(int *pnX, int *pnY)
{
	DWORD dwSince, dwNow, dwStart;
	DWORD dwEnd, dwLast, dwRise;
	int nShake;
	D2SEED *ptSeed;

	dwNow = GetTickCount();
	dwStart = sgdwScreenShakeBegin;
	dwRise = sgdwShakeRiseTime;
	dwLast = sgdwShakeLast;
	dwEnd = sgdwTremorEndTick;
	dwSince = dwNow - dwStart;
	nShake = 0;
	if (dwSince > dwEnd + dwLast + dwRise)
	{
		ViewUpdateShakeSound(0);
		sgnShakeAmplitude = 0;
		sgnShakeOffsetX = 0;
		sgnShakeOffsetY = 0;
		return;
	}
	if (dwSince < dwRise)
	{
		if (dwRise != 0)
			nShake = ((sgnShakeAmplitude * dwSince) / dwRise);
	}
	else if (dwSince < dwLast + dwRise)
		nShake = sgnShakeAmplitude;
	else if (dwEnd != 0)
		nShake = (((dwEnd - dwSince + dwLast + dwRise) * sgnShakeAmplitude) / dwEnd);
	if (nShake != 0)
	{
		ptSeed = (D2SEED *)&UnitGetPlayer()->tSeed;
		sgnShakeOffsetX = ClientSeedRand(ptSeed, nShake + nShake) - nShake;
		sgnShakeOffsetY = ClientSeedRand(ptSeed, nShake + nShake) - nShake;
		*pnX += sgnShakeOffsetX;
		*pnY += sgnShakeOffsetY;
	}
	ViewUpdateShakeSound(nShake);
}

static void __fastcall ViewUpdateShakeSound(int nShake)
{
	int nLoud;
	int nNow;
	int nNext;
	int nAbove;

	int nCalc = nShake * 255 / 20;
	if (nCalc > 0)
		nAbove = nCalc;
	else
		nAbove = 0;
	nLoud = nAbove >= 255 ? 255 : nAbove;
	if (nLoud != 0 && sgdwScreenShakeSound == 0)
	{
		sgdwScreenShakeSound = SoundInstCreateOrReuse(452, NULL, 0, 0, 0);
		if (sgdwScreenShakeSound == 0)
			return;
		SoundInstSetVolume(sgdwScreenShakeSound, 0);
	}
	if (sgdwScreenShakeSound == 0)
		return;
	nNow = SoundInstGetVolume(sgdwScreenShakeSound);
	if (nLoud == nNow)
		return;
	if (nLoud > nNow)
	{
		nNext = nNow + 6;
		if (nLoud < nNext)
			nNext = nLoud;
	}
	else
	{
		nNext = nNow - 6;
		if (nLoud > nNext)
			nNext = nLoud;
	}
	if (nNext != 0)
	{
		SoundInstSetVolume(sgdwScreenShakeSound, nNext);
		return;
	}
	SoundInstStopByHandle(sgdwScreenShakeSound);
	sgdwScreenShakeSound = 0;
}

void __fastcall ViewStartShake(int nShake, DWORD dwRise, DWORD dwLast, DWORD dwEnd)
{
	if (dwLast == 0)
		return;
	sgdwScreenShakeBegin = GetTickCount();
	sgdwShakeRiseTime = dwRise;
	sgdwShakeLast = dwLast;
	sgdwTremorEndTick = dwEnd;
	sgnShakeAmplitude = nShake;
}

BOOL __fastcall ViewGetShake(int *pnX, int *pnY)
{
	if (sgnShakeAmplitude == 0)
		return FALSE;
	*pnX = sgnShakeOffsetX;
	*pnY = sgnShakeOffsetY;
	return TRUE;
}

void __fastcall ViewEndShake(void)
{
	sgnShakeAmplitude = 0;
	sgnShakeOffsetX = 0;
	sgnShakeOffsetY = 0;
}
