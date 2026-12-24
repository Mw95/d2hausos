/* The statement logic of EnvSetSnow, EnvSetBlizzard, EnvGetSnowColor, EnvDrawFlash, EnvDrawParticles, EnvAddDrop, EnvToggleNoRain and EnvUpdateSplashes follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\Env.cpp"
#include "D2Client.h"
#include "DataArrays.h"
#include "D2Macros.h"
static DWORD sgdwEnvUnused6fbe8f1c = 0;   /* STAND-IN: dead data (1.07 has 8 unreferenced bytes in front of sgabEnvColor1) */
BOOL sgfEnvThunder = 1; static DWORD sgdwEnvUnused1012c1cc = 0;   /* STAND-IN: dead data */
BYTE sgabEnvColor1[12] = {0};
int sgnEnvAngleTo = 0;
float sgflEnvRain = 0;
int sgnEnvFlash = 0;
static int sgnEnvAngle = 0;
HCELFILE sgahEnvBubble[4] = {0};
int sgnEnvWanted = 0;
int sgnEnvTurn = 0;
DWORD sgadwEnvPhaseRand[4] = {0};
BYTE sgabEnvColor0[12] = {0};
BYTE sgabEnvColorGrey[12] = {0};
int sgnEnvLightning = 0;
BYTE sgabEnvColor2[12] = {0};
int sganEnvRainFrames[4] = {0};
int sgnEnvPeak = 0;
BOOL sgfEnvSecondFlash = 0;
int sgnEnvSnowWind = 0;
int sgnEnvSnowWindCopy = 0;
HCELFILE sgahEnvRain[4] = {0};
BYTE sgabEnvColorLight[12] = {0};
int sganEnvBubbleFrames[4] = {0};
DWORD sgadwEnvPhaseLen[4] = {0};
int sgnEnvSnowRange = 0;
int sgnEnvSnowRangeCopy = 0;
DATAARRAY *sgptEnvSplashes = 0;
DATAARRAY *sgptEnvBubbles = 0;
DATAARRAY *spParticleData = 0;
BOOL sgfEnvStorm = 0;
DWORD sgdwEnvTick = 0;
DWORD sgdw1012eb78 = 0;
BOOL sgfEnvSnow = 0;
BOOL sgfEnvHeavySnow = 0;
BOOL sgfEnvBlizzard = 0;
BOOL sgfEnvNoRain = 0;
int sgnEnvPhase = 0;
BOOL sgfEnvDrawn = 0;
DWORD sgdwEnvSteps = 0;
DWORD sgdwEnvPhaseLeft = 0;
DWORD sgdwEnvPhaseFrames = 0;
static BOOL sgfEnvRained = 0;
static BOOL sgfEnvBubbled = 0;
static int sgnEnvCycleTextFrames = 0;

struct ENVSPLASH
{
	WORD wSerial;
	BYTE unobserved_02[2];
	int nX;
	int nY;
	int nWhichRain;
	int nFrame;
	int nDelay;
};

struct ENVPARTICLE
{
	WORD wSerial;
	BYTE unobserved_02[2];
	int nX;
	int nY;
	int nYEnd;
	int nSize;
	int nSpeed;
	int nPhase;
	BOOL fLanded;
	int nLinger;
	BYTE bColor;
	BYTE bAlpha;
	BYTE unobserved_26[2];
};

typedef long double ENVX87;

#define NUMBER_OF_RAIN_STATES 4
#define NUM_SNOW_SHAPES 8
#define NUM_ENVIRONMENTS 4

static const BYTE sgaabEnvSnowAlpha[4][2] =
{
	{ 80, 200 },
	{ 64, 160 },
	{ 32, 80 },
	{ 64, 160 },
};

static const RECT sgatEnvSnowLine[9] =
{
	{ 0, 0, 0, 1 },
	{ -1, -1, 0, 0 },
	{ 0, -1, 0, 1 },
	{ 1, 0, -1, 1 },
	{ 1, 0, 0, 1 },
	{ 2, -1, -1, 1 },
	{ 1, 1, -2, -1 },
	{ 2, 1, -2, -1 },
	{ 2, -1, -2, 2 },
};

static __inline int EnvRandRange(D2SEED *ptSeed, int nBase, int nRange)
{
	return ClientSeedRand(ptSeed, nRange) + nBase;
}

int __fastcall EnvStartActWeather(BOOL fForce);
static void __fastcall EnvAddDrop(D2SEED *ptSeed);
static void __fastcall EnvUpdateWind(D2SEED *ptSeed);
void __fastcall EnvDrawCelArray(DATAARRAY *ptArray, HCELFILE *phCelFiles);

void __fastcall EnvInit(void)
{
	spParticleData = (DATAARRAY *)DataArraysCreate("Environment Particles", 256, sizeof(ENVPARTICLE));
	DataArraysInit(spParticleData);
	sgnEnvWanted = 0;
	sgptEnvSplashes = (DATAARRAY *)DataArraysCreate("Environment Splashes", 512, sizeof(ENVSPLASH));
	DataArraysInit(sgptEnvSplashes);
	sgptEnvBubbles = (DATAARRAY *)DataArraysCreate("Environment Bubbles", 128, sizeof(ENVSPLASH));
	DataArraysInit(sgptEnvBubbles);
	sgfEnvSecondFlash = 0;
	sgfEnvStorm = 0;
	sgdwEnvTick = 0;
	sgnEnvSnowWind = sgnEnvSnowWindCopy = 42;
	sgnEnvSnowRange = sgnEnvSnowRangeCopy = 170;
}

void __fastcall EnvShutdown(void)
{
	DataArraysFree(spParticleData);
	DataArraysFree(sgptEnvSplashes);
	DataArraysFree(sgptEnvBubbles);
}

/* STAND-IN: dead function (1.14d has it without a caller, 004723f0, in front of the equal line 298) */
int __fastcall EnvGetRainState(void)
{
	return sgnEnvPhase;
}

static __inline void EnvSetLevelSnow(DWORD dwLevel)
{
	D2SEED *ptSeed;

	ptSeed = (D2SEED *)&UnitGetPlayer()->tSeed;
	switch (dwLevel)
	{
	case 109:
	case 110:
	case 111:
	case 112:
		sgnEnvSnowWind = sgnEnvSnowWindCopy = 42;
		sgnEnvSnowRange = sgnEnvSnowRangeCopy = 170;
		sgnEnvPeak = ClientSeedRand(ptSeed, 56) + 32;
		sgnEnvWanted = sgnEnvPeak;
		break;
	case 117:
		sgnEnvSnowWind = 170;
		sgnEnvSnowRange = 56;
		sgnEnvSnowWindCopy = 28;
		sgnEnvSnowRangeCopy = 56;
		sgnEnvPeak = ClientSeedRand(ptSeed, 112) + 32;
		sgnEnvWanted = sgnEnvPeak;
		break;
	case 120:
	case 121:
		sgnEnvSnowWind = 28;
		sgnEnvSnowRange = 28;
		sgnEnvSnowWindCopy = 28;
		sgnEnvSnowRangeCopy = 28;
		sgnEnvAngleTo = 28;
		sgnEnvAngle = 28;
		sgnEnvPeak = 256;
		sgnEnvWanted = sgnEnvPeak;
		break;
	default:
		sgnEnvWanted = sgnEnvPeak;
		if (sgfEnvSnow != FALSE)
			sgfEnvStorm = FALSE;
		else
			sgfEnvStorm = ClientSeedRand(ptSeed, 1) != 0;
		return;
	}
}

static void __fastcall EnvSetRainState(int eState)
{
	UNIT *hCtrlUnit;

#line 298
	D2ASSERTEXPR(eState >= 0 && eState < NUMBER_OF_RAIN_STATES);
	if (sgfEnvNoRain != FALSE && eState != 0)
		return;
	if (sgfEnvBlizzard != FALSE && eState != 2)
		return;
	sgnEnvPhase = eState;
	hCtrlUnit = UnitGetPlayer();
#line 311
	D2ASSERT(hCtrlUnit);
	switch (eState)
	{
	case 0:
		sgnEnvWanted = 0;
		break;
	case 1:
		EnvStartActWeather(FALSE);
		sgnEnvPeak = ClientSeedRand(&hCtrlUnit->tSeed, 224) + 32;
		break;
	case 2:
		EnvSetLevelSnow(DungeonRoomGetLevelId(UnitGetControlRoom()));
		break;
	case 3:
		sgfEnvStorm = FALSE;
		break;
	}
}

void __fastcall EnvResetParticles(void)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	DataArraysReset(spParticleData);
#line 347
	D2ASSERT(spParticleData->nTotalCount == 0);
}

/* STAND-IN: dead function (1.14d has it without a caller, 00473dc0; the lines 762 - 1393 are 1.10's plus 2): the only writer of the switch that EnvSetRainState reads */
void __fastcall EnvToggleNoRain(void)
{
	sgfEnvNoRain = !sgfEnvNoRain;
	if (sgfEnvNoRain != FALSE)
	{
		sgfEnvBlizzard = FALSE;
		EnvSetRainState(0);
		EnvResetParticles();
	}
	else
		EnvStartActWeather(TRUE);
}

static __inline void EnvStopSnow(void)
{
	if (sgfEnvBlizzard != FALSE)
		sgfEnvBlizzard = FALSE;
	if (sgfEnvSnow != FALSE)
		EnvResetParticles();
	sgfEnvSnow = FALSE;
}

static __inline void EnvInitWind(void)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;

	hCtrlUnit = UnitGetPlayer();
	if (hCtrlUnit != NULL)
	{
		ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
		sgnEnvTurn = EnvRandRange(ptSeed, 125, 375);
		sgnEnvFlash = EnvRandRange(ptSeed, 500, 1500);
		sgnEnvAngleTo = sgnEnvAngle = ClientSeedRand(ptSeed, 71) + 92;
	}
	else
	{
#line 399
		ErrorManagerLog("Env problem with latency at line %d of file %s", __LINE__, D2_THIS_FILE);
		sgnEnvTurn = 312;
		sgnEnvFlash = 1250;
		sgnEnvAngle = 127;
		sgnEnvAngleTo = 127;
	}
}

static __inline void EnvSetSnow(BOOL fForce, BOOL fSnow)
{
	if (sgfEnvStorm != FALSE && fSnow != FALSE)
		sgfEnvStorm = FALSE;
	if (sgfEnvBlizzard != FALSE && fSnow == FALSE)
		sgfEnvBlizzard = FALSE;
	if (fSnow != sgfEnvSnow || fForce != FALSE)
		EnvResetParticles();
	sgfEnvSnow = fSnow;
}

static __inline void EnvSetBlizzard(BOOL fBlizzard)
{
	sgfEnvBlizzard = fBlizzard;
	if (fBlizzard != FALSE)
		EnvSetRainState(2);
}

int __fastcall EnvStartActWeather(BOOL fForce)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	GAMEROOM *hRoom;
	DWORD dwLevel;
	BOOL fBlizzard;
	int nDry;

	hCtrlUnit = UnitGetPlayer();
	if (hCtrlUnit == NULL)
		return 0;
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	hRoom = UnitGetControlRoom();
	if (hRoom == NULL)
		return 0;
	dwLevel = DungeonRoomGetLevelId(hRoom);
	if (DrlgGetActNum(dwLevel) != 4)
	{
		EnvSetSnow(FALSE, FALSE);
		EnvInitWind();
		return 0;
	}
	EnvInitWind();
	fBlizzard = FALSE;
	nDry = 0;
	switch (dwLevel)
	{
	case 109:
	case 110:
	case 111:
	case 112:
		sgfEnvHeavySnow = FALSE;
		nDry = 25;
		break;
	case 120:
	case 121:
		fBlizzard = TRUE;
		sgfEnvHeavySnow = TRUE;
		nDry = 0;
		break;
	case 117:
		sgfEnvHeavySnow = TRUE;
		nDry = 0;
		break;
	}
	if (ClientSeedRand(ptSeed, 100) < nDry && fForce == FALSE)
	{
		EnvStopSnow();
		return 0;
	}
	EnvSetBlizzard(fBlizzard);
	EnvSetSnow(fForce, TRUE);
	return 0;
}

void __fastcall EnvLoadLevel(DWORD dwLevel)
{
	char szPath[MAX_PATH];
	DWORD dwSize;
	int i;
	BYTE b;

	EnvStartActWeather(TRUE);
	if (sgfEnvDrawn == FALSE)
	{
		EnvInitWind();
		sgfEnvDrawn = 1;
	}
	sgadwEnvPhaseLen[0] = 7500;
	sgadwEnvPhaseLen[1] = 250;
	sgadwEnvPhaseLen[2] = 3000;
	sgadwEnvPhaseLen[3] = 125;
	if (DrlgGetActNum(dwLevel) == 2)
		sgadwEnvPhaseLen[2] = sgadwEnvPhaseLen[2] * 3;
	if (DrlgGetActNum(dwLevel) == 4)
		sgadwEnvPhaseLen[2] = sgadwEnvPhaseLen[2] * 3;
	sgadwEnvPhaseRand[1] = 250;
	sgadwEnvPhaseRand[2] = 3000;
	sgadwEnvPhaseRand[0] = 7500;
	sgadwEnvPhaseRand[3] = 50;
	for (i = 0; i < 12; i++)
	{
		b = (BYTE)(98 - i * 80 / 12);
		sgabEnvColor0[i] = D2WinPaletteGetColor(b, (BYTE)(b + 25), b);
		b = (BYTE)(45 - i * 40 / 12);
		sgabEnvColor1[i] = D2WinPaletteGetColor(b, (BYTE)(b + 10), b);
		b = (BYTE)(25 - i * 24 / 12);
		sgabEnvColor2[i] = D2WinPaletteGetColor(b, (BYTE)(b + 5), b);
		b = (BYTE)(120 + i * 80 / 12);
		sgabEnvColorGrey[i] = D2WinPaletteGetColor(b, b, b);
		b = (BYTE)(170 + i * 80 / 12);
		sgabEnvColorLight[i] = D2WinPaletteGetColor(b, b, b);
	}
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain1", "DATA\\GLOBAL");
	sgahEnvRain[0] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain2", "DATA\\GLOBAL");
	sgahEnvRain[1] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain3", "DATA\\GLOBAL");
	sgahEnvRain[2] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain4", "DATA\\GLOBAL");
	sgahEnvRain[3] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	for (i = 0; i < 4; i++)
		sganEnvRainFrames[i] = D2CMPCelFileGetNumFrames(sgahEnvRain[i]);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble1", "DATA\\GLOBAL");
	sgahEnvBubble[0] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble2", "DATA\\GLOBAL");
	sgahEnvBubble[1] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble3", "DATA\\GLOBAL");
	sgahEnvBubble[2] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble4", "DATA\\GLOBAL");
	sgahEnvBubble[3] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	for (i = 0; i < 4; i++)
		sganEnvBubbleFrames[i] = D2CMPCelFileGetNumFrames(sgahEnvBubble[i]);
	sgflEnvRain = 0;
}

void __fastcall EnvUnload(void)
{
	int i;

	for (i = 0; i < 4; i++)
	{
		if (sgahEnvRain[i] != 0)
		{
			ArchiveFreeCel(sgahEnvRain[i]);
			sgahEnvRain[i] = 0;
		}
	}
	for (i = 0; i < 4; i++)
	{
		if (sgahEnvBubble[i] != 0)
		{
			ArchiveFreeCel(sgahEnvBubble[i]);
			sgahEnvBubble[i] = 0;
		}
	}
}

void __fastcall EnvResetSplashesAndBubbles(BOOL fWeather)
{
	DataArraysReset(sgptEnvSplashes);
	DataArraysReset(sgptEnvBubbles);
	if (fWeather != FALSE)
		EnvStartActWeather(fWeather);
}

void __fastcall EnvStartLightning(BOOL fThunder)
{
	if (sgfEnvStorm == FALSE)
	{
		sgfEnvSecondFlash = 0;
		sgfEnvStorm = 1;
		sgnEnvLightning = 1;
		sgfEnvThunder = fThunder;
	}
}

void EnvUpdateSplashes(void)
{
	BOOL fPerspective;
	ENVSPLASH *tSplash;
	int i;

	fPerspective = D2GfxGetPerspective();
	tSplash = (ENVSPLASH *)sgptEnvSplashes->pbElements;
	for (i = 0; i <= sgptEnvSplashes->nLastUsed; i++, tSplash++)
	{
		if (tSplash->wSerial == 0)
			continue;
		if (fPerspective == FALSE)
		{
			tSplash->nX -= sgnViewDX;
			tSplash->nY -= sgnViewDY;
		}
		tSplash->nDelay--;
		if (tSplash->nDelay <= 0)
		{
			tSplash->nFrame++;
			tSplash->nDelay = 2;
			if (tSplash->nFrame >= sganEnvRainFrames[tSplash->nWhichRain])
				DataArraysFreeElement(sgptEnvSplashes, i << 16);
		}
	}
}

void __fastcall EnvUpdateBubbles(D2SEED *ptSeed)
{
	BOOL fPerspective;
	ENVSPLASH *tSplash;
	int i;

	fPerspective = D2GfxGetPerspective();
	tSplash = (ENVSPLASH *)sgptEnvBubbles->pbElements;
	for (i = 0; i <= sgptEnvBubbles->nLastUsed; i++, tSplash++)
	{
		if (tSplash->wSerial == 0)
			continue;
		if (fPerspective == FALSE)
		{
			tSplash->nX -= sgnViewDX;
			tSplash->nY -= sgnViewDY;
		}
		if (--tSplash->nDelay > 0)
			continue;
		tSplash->nDelay = 2;
		if (++tSplash->nFrame >= sganEnvBubbleFrames[tSplash->nWhichRain])
			DataArraysFreeElement(sgptEnvBubbles, i << 16);
	}
}

void __fastcall EnvAddSplash(int nX, int nY, int nGameX, int nGameY)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	ENVSPLASH *tSplash;
	DWORD dwHandle;
	int nRow, nDist, nHalf, nDraw;

	hCtrlUnit = UnitGetPlayer();
#line 720
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	dwHandle = DataArraysAlloc(sgptEnvSplashes);
	if (dwHandle == -1)
		return;
	tSplash = (ENVSPLASH *)sgptEnvSplashes->pbElements + (short)((int)dwHandle >> 16);
	if (D2GfxGetPerspective() != FALSE)
	{
		tSplash->nX = (ClientSeedRand(ptSeed, 5) << 16) + nGameX;
		tSplash->nY = (ClientSeedRand(ptSeed, 5) << 16) + nGameY;
	}
	else
	{
		nRow = ClientSeedRand(ptSeed, 80);
		nDist = nRow - 40;
		nHalf = ClientAbs(nDist);
		nHalf = 80 - (nHalf << 1);
		nDraw = ClientSeedRand(ptSeed, nHalf * 2);
		tSplash->nX = nDraw - nHalf + nX;
		tSplash->nY = nRow + nY;
	}
	tSplash->nWhichRain = (ClientSeedNext(ptSeed) & 1) + 2;
#line 744
	D2ASSERT(tSplash->nWhichRain >= 0 && tSplash->nWhichRain < 4);
	tSplash->nFrame = 0;
	tSplash->nDelay = 2;
}

void __fastcall EnvAddBubble(int nX, int nY, int nGameX, int nGameY)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	int nRow, nDist, nHalf, nDraw;
	ENVSPLASH *tSplash;
	DWORD dwHandle;

	hCtrlUnit = UnitGetPlayer();
#line 762
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	dwHandle = DataArraysAlloc(sgptEnvBubbles);
	if (dwHandle == -1)
		return;
	tSplash = (ENVSPLASH *)sgptEnvBubbles->pbElements + (short)((int)dwHandle >> 16);
	if (D2GfxGetPerspective() != FALSE)
	{
		tSplash->nX = ((ClientSeedRand(ptSeed, 5) - 2) << 16) + nGameX;
		tSplash->nY = ((ClientSeedRand(ptSeed, 5) - 2) << 16) + nGameY;
	}
	else
	{
		nRow = ClientSeedRand(ptSeed, 80);
		nDist = nRow - 40;
		nHalf = ClientAbs(nDist);
		nHalf = 80 - (nHalf << 1);
		nDraw = ClientSeedRand(ptSeed, nHalf * 2);
		tSplash->nX = nDraw - nHalf + nX;
		tSplash->nY = nY + nRow - 30;
	}
	tSplash->nFrame = 0;
	tSplash->nWhichRain = 2;
	tSplash->nDelay = 2;
}

static __inline void EnvGetLevelWeather(BOOL *pfRain, BOOL *pfBubbles)
{
	UNIT *ptUnit;
	DWORD hLevel;

	ptUnit = UnitGetPlayer();
	*pfRain = FALSE;
	*pfBubbles = FALSE;
	if (ptUnit != NULL)
	{
		hLevel = DungeonRoomGetLevelId(UnitGetPathRoom(ptUnit));
		*pfRain = LvlTblsGetRain(hLevel) != 0;
		*pfBubbles = LvlTblsGetMud(hLevel) != 0;
	}
}

BOOL __fastcall EnvTestLevelHasBubbles(void)
{
	BOOL fRain, fBubbles;

	EnvGetLevelWeather(&fRain, &fBubbles);
	return fBubbles;
}

static __inline void EnvUpdateDrops(D2SEED *ptSeed)
{
	ENVPARTICLE *ptParticle;
	float flWind;
	float flSpeed;
	int i, nDX, nDY;

	if (sgfEnvSnow != FALSE)
	{
		flWind = (float)fabs(D2QSSocketCosine(sgnEnvAngle));
		if (flWind < 0.25f)
			flWind = 0.25f;
	}
	else
		flWind = sgflEnvRain * 0.15f + 0.85f;
	ptParticle = (ENVPARTICLE *)spParticleData->pbElements;
	for (i = 0; i <= spParticleData->nLastUsed; i++, ptParticle++)
	{
		if (ptParticle->wSerial == 0)
			continue;
		flSpeed = (float)(int)(__int64)(ptParticle->nSpeed * flWind);
		nDX = (int)(__int64)((ENVX87)D2QSSocketCosine(sgnEnvAngle) * flSpeed);
		nDY = (int)(__int64)((ENVX87)D2QSSocketSine(sgnEnvAngle) * flSpeed);
		ptParticle->nY += nDY - sgnViewDY;
		if (ptParticle->nY > ptParticle->nYEnd)
			ptParticle->fLanded = 1;
		if (ptParticle->fLanded != FALSE)
		{
			if (ptParticle->nLinger == 0)
			{
				DataArraysFreeElement(spParticleData, i << 16);
				if (spParticleData->nTotalCount < sgnEnvWanted)
					EnvAddDrop(ptSeed);
			}
			else
			{
				ptParticle->nSpeed = 0;
				nDX = 0;
				ptParticle->nLinger--;
			}
		}
		if (ptParticle->wSerial == 0)
			continue;
		if (sgfEnvSnow != FALSE && ptParticle->fLanded == FALSE)
			nDX += (int)(__int64)((ENVX87)D2QSSocketSine((sgdwEnvSteps * 512 / 25 + ptParticle->nPhase) & 511) * 2);
		ptParticle->nX = ptParticle->nX - sgnViewDX + nDX;
		if (ptParticle->nX >= gnScreenWidth)
			ptParticle->nX -= gnScreenWidth;
		if (ptParticle->nX < 0)
			ptParticle->nX += gnScreenWidth;
	}
	sgdwEnvSteps++;
}

static __inline void EnvUpdatePhase(D2SEED *ptSeed)
{
	int nPhase;

	nPhase = sgnEnvPhase;
	if (sgfEnvBlizzard != FALSE && nPhase != 2)
	{
		EnvSetRainState(2);
	}
	else
	{
		if (sgdwEnvPhaseLeft == 0)
		{
			nPhase++;
			if (nPhase == 4)
			{
				nPhase = 0;
			}
			sgdwEnvPhaseFrames = EnvRandRange(ptSeed, sgadwEnvPhaseLen[nPhase], sgadwEnvPhaseRand[nPhase]);
			sgdwEnvPhaseLeft = sgdwEnvPhaseFrames;
			EnvSetRainState(nPhase);
		}
		sgdwEnvPhaseLeft--;
		if (nPhase == 1)
		{
			sgnEnvWanted = (sgdwEnvPhaseFrames - sgdwEnvPhaseLeft) * sgnEnvPeak / sgdwEnvPhaseFrames;
		}
		else if (nPhase == 3)
		{
			sgnEnvWanted = sgnEnvPeak * sgdwEnvPhaseLeft / sgdwEnvPhaseFrames;
		}
		sgflEnvRain = (float)((float)sgnEnvWanted * 0.00390625f);
	}
	EnvUpdateWind(ptSeed);
}

void __fastcall EnvUpdateWeather(void)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	BOOL fRain, fBubbles;
	DWORD dwTick;

	EnvGetLevelWeather(&fRain, &fBubbles);
	if (fRain == FALSE && sgfEnvRained != FALSE)
	{
		if (spParticleData->nTotalCount != 0)
			DataArraysReset(spParticleData);
		if (sgptEnvSplashes->nTotalCount != 0)
			DataArraysReset(sgptEnvSplashes);
	}
	if (fBubbles == FALSE && sgfEnvBubbled != FALSE && sgptEnvBubbles->nTotalCount != 0)
		DataArraysReset(sgptEnvBubbles);
	sgfEnvRained = fRain;
	sgfEnvBubbled = fBubbles;
	dwTick = GameGetFrame();
	hCtrlUnit = UnitGetPlayer();
#line 1349
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	if (dwTick <= sgdwEnvTick)
		return;
	sgdwEnvTick = dwTick;
	if (fRain != FALSE)
	{
		if (spParticleData->nTotalCount != 0)
			EnvUpdateDrops(ptSeed);
		EnvUpdateSplashes();
		EnvUpdatePhase(ptSeed);
	}
	else
		sgflEnvRain = 0;
	if (fBubbles != FALSE)
		EnvUpdateBubbles(ptSeed);
}

static __inline void EnvGetSnowColor(int nSize, BYTE *pbColor, BYTE *pbAlpha)
{
	BOOL fLight;
	int nPeriodOfDay;
	int nShade;

	switch (D2GfxGetDisplayType())
	{
	case 1:
	case 2:
	case 3:
	case 6:
		fLight = FALSE;
		break;
	default:
		fLight = TRUE;
		break;
	}
	DungeonRoomGetLevelId(UnitGetControlRoom());
	nPeriodOfDay = EnvGetCycleValue(ghAct, NULL);
#line 852
	D2ASSERTEXPR(nPeriodOfDay >= 0 && nPeriodOfDay < NUM_ENVIRONMENTS);
	if (pbAlpha != NULL)
		*pbAlpha = sgaabEnvSnowAlpha[nPeriodOfDay][1];
	if (pbColor != NULL)
	{
		nShade = nSize * 12 / NUM_SNOW_SHAPES;
		if (fLight != FALSE)
		{
			*pbColor = sgabEnvColorLight[nShade];
			return;
		}
		switch (nPeriodOfDay)
		{
		case 2:
			nShade /= 4;
			break;
		case 1:
		case 3:
			nShade /= 2;
			break;
		}
		*pbColor = sgabEnvColorGrey[nShade];
	}
}

static void __fastcall EnvAddDrop(D2SEED *ptSeed)
{
	ENVPARTICLE *tParticle;
	DWORD dwHandle;
	DWORD dwColor;
	float flDepth;

	dwHandle = DataArraysAlloc(spParticleData);
	if (dwHandle == -1)
		return;
	tParticle = (ENVPARTICLE *)spParticleData->pbElements + (short)((int)dwHandle >> 16);
	tParticle->fLanded = 0;
	tParticle->nX = EnvRandRange(ptSeed, 0, gnScreenWidth);
	tParticle->nYEnd = EnvRandRange(ptSeed, 40, gnScreenHeight - 87);
	tParticle->nY = EnvRandRange(ptSeed, -20, tParticle->nYEnd + 20);
	tParticle->nPhase = EnvRandRange(ptSeed, 0, 512);
	flDepth = (float)(tParticle->nYEnd - 40) / (gnScreenHeight - 87);
	if (sgfEnvSnow != FALSE)
	{
		tParticle->bAlpha = 255;
		if (ClientSeedRand(ptSeed, 100) < 15)
			tParticle->nLinger = 1;
		else
			tParticle->nLinger = 1;
		tParticle->nSpeed = 8 - (int)(__int64)(flDepth * -28.0f);
		tParticle->nSize = (tParticle->nYEnd - 40) * 7 / (gnScreenHeight - 87);
		if (sgfEnvHeavySnow != FALSE)
			tParticle->nSize++;
#line 910
		D2ASSERTEXPR(tParticle->nSize < NUM_SNOW_SHAPES && tParticle->nSize >= 0);
		EnvGetSnowColor(tParticle->nSize, &tParticle->bColor, &tParticle->bAlpha);
	}
	else
	{
		dwColor = ClientSeedRand(ptSeed, 12);
		switch (EnvGetCycleValue(ghAct, NULL))
		{
		case 2:
			tParticle->bColor = sgabEnvColor2[dwColor];
			tParticle->bAlpha = 255;
			break;
		case 1:
		case 3:
			tParticle->bColor = sgabEnvColor1[dwColor];
			tParticle->bAlpha = 255;
			break;
		case 0:
			tParticle->bColor = sgabEnvColor0[dwColor];
			tParticle->bAlpha = 127;
			break;
		}
		tParticle->nSize = 4 - (int)(__int64)(flDepth * -8.0f);
		tParticle->nSpeed = 15 - (int)(__int64)(flDepth * -15.0f);
		tParticle->nLinger = 3;
	}
}

static void __fastcall EnvUpdateWind(D2SEED *ptSeed)
{
	int nStep;
	int nTo, nAngle;

	while (spParticleData->nTotalCount < sgnEnvWanted)
		EnvAddDrop(ptSeed);
	nStep = sgfEnvSnow ? 1 : 2;
	nTo = sgnEnvAngleTo;
	nAngle = sgnEnvAngle;
	if (nTo < nAngle)
	{
		nAngle -= nStep;
		sgnEnvAngle = ClientMax(nTo, nAngle);
	}
	else if (nTo > nAngle)
	{
		nAngle += nStep;
		sgnEnvAngle = ClientMin(nTo, nAngle);
	}
	if (!--sgnEnvTurn)
	{
		if (sgfEnvSnow != FALSE)
		{
			sgnEnvTurn = ClientSeedRand(ptSeed, 875) + 250;
			sgnEnvAngleTo = EnvRandRange(ptSeed, sgnEnvSnowWind, sgnEnvSnowRange);
		}
		else
		{
			sgnEnvTurn = ClientSeedRand(ptSeed, 375) + 125;
			sgnEnvAngleTo = ClientSeedRand(ptSeed, 71) + 92;
		}
	}
	if (sgfEnvStorm != FALSE)
	{
		if (!--sgnEnvFlash)
			sgnEnvLightning = 1;
	}
}

static void __fastcall EnvDrawParticles(D2SEED *ptSeed);

static __inline void EnvDrawFlash(void)
{
	int nLeft, nRight, nBottom;

	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	switch (ScrollGetSplit())
	{
	case 1:
		nRight -= gnScreenWidth / 4 * 2;
		break;
	case 2:
		nLeft = gnScreenWidth / 4 * 2;
		break;
	}
	D2GfxScaleFillSpan(nLeft, 0, nRight, nBottom, 255, 5);
}

void __fastcall EnvDrawWeather(void)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	DWORD dwInst;
	BOOL fRain, fBubbles;
	int nX;

	EnvGetLevelWeather(&fRain, &fBubbles);
	hCtrlUnit = UnitGetPlayer();
#line 1393
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	if (sgfEnvStorm != FALSE && sgnEnvLightning != 0)
	{
		if (--sgnEnvLightning == 0)
		{
			if (sgfEnvSecondFlash == FALSE)
			{
				sgnEnvFlash = 3;
				sgfEnvSecondFlash = 1;
			}
			else
			{
				nX = ClientSeedRand(ptSeed, 1500) + 500;
				sgfEnvSecondFlash = 0;
				sgnEnvFlash = nX;
				if (sgfEnvThunder != FALSE)
				{
					dwInst = SoundInstCreateOrReuse(202, NULL, ClientSeedRand(ptSeed, 50) + 25, 0, 0);
					if (dwInst != 0)
					SoundInstSetHandlePlace(dwInst, ClientSeedRand(ptSeed, 400) - 200, ClientSeedRand(ptSeed, 400) - 200, 0);
				}
				else
					sgfEnvThunder = 1;
			}
		}
		if (sgdwFramesPerSecond >= 10)
		{
			EnvDrawFlash();
			return;
		}
	}
	if (fRain == FALSE || spParticleData->nTotalCount == 0)
		return;
	EnvDrawParticles(ptSeed);
}

static void __fastcall EnvDrawParticles(D2SEED *ptSeed)
{
	ENVPARTICLE *ptParticle;
	const RECT *ptLine;
	int nLeft, nRight, nBottom;
	int i, nX, nY, nX2, nY2, nRows, nDX, nDY;

	if (D2GfxGetFlatLighting() != FALSE)
		return;
	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	switch (ScrollGetSplit())
	{
	case 1:
		nRight -= gnScreenWidth / 4 * 2;
		break;
	case 2:
		nLeft = gnScreenWidth / 4 * 2;
		break;
	}
	ptParticle = (ENVPARTICLE *)spParticleData->pbElements;
	for (i = 0; i <= spParticleData->nLastUsed; i++, ptParticle++)
	{
		if (ptParticle->wSerial == 0)
			continue;
		if (sgfEnvSnow != FALSE)
		{
			if (ptParticle->nX < nLeft || ptParticle->nX >= nRight || ptParticle->nY < 0 || ptParticle->nY >= nBottom)
				continue;
			if (ptParticle->nSize >= NUM_SNOW_SHAPES || ptParticle->nSize < 0)
				continue;
			ptLine = &sgatEnvSnowLine[ptParticle->nSize];
			D2GfxScaleDrawLine(ptParticle->nX + ptLine->left, ptParticle->nY + ptLine->top, ptParticle->nX + ptLine->right, ptParticle->nY + ptLine->bottom, ptParticle->bColor, ptParticle->bAlpha);
			ptLine = &sgatEnvSnowLine[ptParticle->nSize + 1];
			D2GfxScaleDrawLine(ptParticle->nX + ptLine->left, ptParticle->nY + ptLine->top, ptParticle->nX + ptLine->right, ptParticle->nY + ptLine->bottom, ptParticle->bColor, ptParticle->bAlpha);
		}
		else if (ptParticle->fLanded != FALSE)
		{
			nX = ptParticle->nX;
			if (nX < nLeft || nX >= nRight)
				continue;
			nY = ptParticle->nY;
			if (nY < 0 || nY >= nBottom)
				continue;
			D2GfxScaleDrawLine(nX, nY, nX, nY, ptParticle->bColor, ptParticle->bAlpha);
		}
		else
		{
			nDX = (int)(__int64)((ENVX87)D2QSSocketCosine(sgnEnvAngle) * ptParticle->nSize);
			nDY = (int)(__int64)((ENVX87)D2QSSocketSine(sgnEnvAngle) * ptParticle->nSize);
			nY = ptParticle->nY;
			nRows = ptParticle->nYEnd - nY;
			if (nDY > nRows)
			{
				nDX = nRows * nDX / nDY;
				nDY = nRows;
			}
			nX = ptParticle->nX;
			nX2 = nX + nDX;
			nY2 = nY + nDY;
			if (nX < nLeft || nX >= nRight || nY < 0 || nY >= nBottom)
			{
				if (nX2 < nLeft || nX2 >= nRight || nY2 < 0 || nY2 >= nBottom)
					continue;
			}
			D2GfxScaleDrawLine(nX, nY, nX2, nY2, ptParticle->bColor, ptParticle->bAlpha);
		}
	}
}

void __fastcall EnvDrawCelArray(DATAARRAY *ptArray, HCELFILE *phCelFiles)
{
	D2CELCONTEXT tContext;
	ENVSPLASH *tSplash;
	BOOL fPerspective;
	int nShift, nQuarter, nLeft, nRight, nBottom;
	int i, nDrawX, nDrawY;

	fPerspective = D2GfxGetPerspective();
	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	nShift = 0;
	switch (ScrollGetSplit())
	{
	case 1:
		nQuarter = gnScreenWidth / 4;
		nShift = -nQuarter;
		nRight -= nQuarter * 2;
		break;
	case 2:
		nQuarter = gnScreenWidth / 4;
		nLeft = nQuarter * 2;
		nShift = nQuarter;
		break;
	}
	for (i = 0; i < 18; i++)
		((DWORD *)&tContext)[i] = 0;
	tSplash = (ENVSPLASH *)ptArray->pbElements;
	for (i = 0; i <= ptArray->nLastUsed; i++, tSplash++)
	{
		if (tSplash->wSerial == 0)
			continue;
		if (fPerspective != FALSE)
		{
			int nX, nY;

			if (D2GfxScaleTestPerspectiveRange(tSplash->nX, tSplash->nY) != FALSE)
			{
				D2GfxScaleProjectPoint(tSplash->nX, tSplash->nY, 0, &nX, &nY);
				nX += nShift;
				if (nX >= nLeft && nX < nRight && nY >= 0 && nY < nBottom)
				{
					tContext.hCelFile = phCelFiles[tSplash->nWhichRain];
					tContext.dwFrame = tSplash->nFrame;
					if (D2GfxScaleDrawCel(&tContext, nX, nY, -1, 3, 0) != 0)
						continue;
				}
			}
			DataArraysFreeElement(ptArray, i << 16);
		}
		else
		{
			nDrawX = tSplash->nX + nShift;
			nDrawY = tSplash->nY;
			if (nDrawX < nLeft || nDrawX >= nRight || nDrawY < 0 || nDrawY >= nBottom)
				continue;
			tContext.hCelFile = phCelFiles[tSplash->nWhichRain];
			tContext.dwFrame = tSplash->nFrame;
			D2GfxScaleDrawCel(&tContext, nDrawX, nDrawY, -1, 3, 0);
		}
	}
}

void __fastcall EnvDrawSplashesAndBubbles(void)
{
	if (sgptEnvSplashes->nTotalCount != 0)
		EnvDrawCelArray(sgptEnvSplashes, sgahEnvRain);
	if (sgptEnvBubbles->nTotalCount != 0)
		EnvDrawCelArray(sgptEnvBubbles, sgahEnvBubble);
}

BOOL __fastcall EnvTestLevelHasRain(void)
{
	BOOL fRain, fBubbles;

	if (sgfEnvSnow != FALSE)
		return FALSE;
	EnvGetLevelWeather(&fRain, &fBubbles);
	return fRain;
}

float __fastcall EnvGetRainStrength(void)
{
	return sgflEnvRain;
}

void __fastcall EnvSetUnreadValue(DWORD dwValue)
{
	sgdw1012eb78 = dwValue;
}

void __fastcall EnvOnCommandIgnored(BYTE *pbCmd)
{
}

void __fastcall EnvStubFirst(void)
{
}

void __fastcall EnvStubSecond(void)
{
}

void __fastcall EnvDrawCycleText(void)
{
}

void __fastcall EnvInitStub(void)
{
}

void __fastcall EnvShutdownStub(void)
{
}
