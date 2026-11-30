#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\GAME\\Env.cpp"
#include "D2Client.h"
#include "DataArrays.h"
#include "D2Macros.h"

BOOL sgfEnvThunder = 1;
char sgaszEnvPeriod[6][48] =
	{ "End of night, start of dawn", "End of dawn, start of day", "Daytime", "End of day, start of dusk",
	"End of dusk, start of night", "Nightime" };
BYTE sgabEnvColor1[12] = {0};
int sgnEnvAngleTo = 0;
float sgflEnvRain = 0;
int sgnEnvFlash = 0;
BYTE sgabEnvColorGrey[12] = {0};
static int sgnEnvAngle = 0;
HCELFILE sgahEnvBubble[4] = {0};
int sgnEnvWanted = 0;
int sgnEnvTurn = 0;
DWORD sgadwEnvPhaseRand[4] = {0};
BYTE sgabEnvColor0[12] = {0};
int sgnEnvLightning = 0;
BYTE sgabEnvColor2[12] = {0};
int sganEnvRainFrames[4] = {0};
DWORD sgdwEnvPeak = 0;
BOOL sgfEnvSecondFlash = 0;
BYTE sgb84Unused[4] = {0};
HCELFILE sgahEnvRain[4] = {0};
int sganEnvBubbleFrames[4] = {0};
BYTE sgba8Unused[4] = {0};
DWORD sgadwEnvPhaseLen[4] = {0};
DATAARRAY *sgptEnvSplashes = 0;
DATAARRAY *sgptEnvBubbles = 0;
DATAARRAY *sgptEnvParticles = 0;
BOOL sgfEnvStorm = 0;
DWORD sgdwEnvTick = 0;
DWORD sgdw1012eb78 = 0;
BYTE sgbd4Unused[4] = {0};
BOOL sgf1012eb80 = 0;
BOOL sgfEnvDrawn = 0;
DWORD sgdwEnvSteps = 0;
DWORD sgdwEnvPhaseLeft = 0;
DWORD sgdwEnvPhaseFrames = 0;
DWORD sgdwEnvPhase = 0;
BOOL sgfEnvRained = 0;
BOOL sgfEnvBubbled = 0;
int sgnEnvPeriodTextFrames = 0;
int sgnEnvCycleTextFrames = 0;

struct ENVSPLASH
{
 	WORD		wSerial;
 	BYTE		unobserved_02[2];
 	int			nX;
 	int			nY;
 	int			nWhichRain;
 	int			nFrame;
 	int			nDelay;
};

struct ENVPARTICLE
{
 	WORD		wSerial;
 	BYTE		unobserved_02[2];
 	int			nX;
 	int			nY;
 	int			nYEnd;
 	int			nLength;
 	int			nSpeed;
 	int			nPhase;
 	BOOL		fLanded;
 	int			nLinger;
 	BYTE		bColor;
 	BYTE		bAlpha;
 	BYTE		unobserved_26[2];
};

typedef long double ENVX87;

typedef float (__stdcall *PFNENVANGLE)(int nAngle);
#define FogCosine	((PFNENVANGLE)FogD2QSSocketCosineRaw)
#define FogSine		((PFNENVANGLE)FogD2QSSocketSineRaw)

static void __fastcall EnvAddDrop(D2SEED *ptSeed);
static void __fastcall EnvUpdateDrops(D2SEED *ptSeed);
void __fastcall EnvDrawCelArray(DATAARRAY *ptArray, HCELFILE *phCelFiles);

void __fastcall EnvInit(void)
{
	sgptEnvParticles = (DATAARRAY *)FogDataArraysCreate("Environment Particles", 256,
		sizeof(ENVPARTICLE));
	FogDataArraysInit(sgptEnvParticles);
	sgnEnvWanted = 0;
	sgptEnvSplashes = (DATAARRAY *)FogDataArraysCreate("Environment Splashes", 512, sizeof(ENVSPLASH));
	FogDataArraysInit(sgptEnvSplashes);
	sgptEnvBubbles = (DATAARRAY *)FogDataArraysCreate("Environment Bubbles", 128, sizeof(ENVSPLASH));
	FogDataArraysInit(sgptEnvBubbles);
	sgfEnvSecondFlash = 0;
	sgfEnvStorm = 0;
	sgdwEnvTick = 0;
}

void __fastcall EnvShutdown(void)
{
	FogDataArraysFree(sgptEnvParticles);
	FogDataArraysFree(sgptEnvSplashes);
	FogDataArraysFree(sgptEnvBubbles);
}

void __fastcall EnvLoadLevel(DWORD dwLevel)
{
	char szPath[MAX_PATH];
	DWORD dwSize;
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	int i, nA;
	BYTE b;

	if (!sgfEnvDrawn)
	{
		hCtrlUnit = UnitGetPlayer();
		if (hCtrlUnit)
		{
			ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
			sgnEnvTurn = D2CommonSeedRand(ptSeed, 375) + 125;
			sgnEnvFlash = D2CommonSeedRand(ptSeed, 1500) + 500;
			nA = D2CommonSeedRand(ptSeed, 71) + 92;
			sgnEnvAngle = nA;
			sgnEnvAngleTo = nA;
			sgfEnvDrawn = 1;
		}
		else
		{
#line 236
			FogErrorManagerLog("Env problem with latency at line %d of file %s", __LINE__, D2_THIS_FILE);
			sgnEnvTurn = 312;
			sgnEnvFlash = 1250;
			sgnEnvAngle = 127;
			sgnEnvAngleTo = 127;
		}
	}
	sgadwEnvPhaseLen[0] = 7500;
	sgadwEnvPhaseLen[1] = 250;
	sgadwEnvPhaseLen[2] = 3000;
	sgadwEnvPhaseLen[3] = 125;
	if (D2CommonDrlgGetActNum(0, dwLevel) == 2)
		sgadwEnvPhaseLen[2] = sgadwEnvPhaseLen[2] * 3;
	sgadwEnvPhaseRand[1] = 250;
	sgadwEnvPhaseRand[2] = 3000;
	sgadwEnvPhaseRand[0] = 7500;
	sgadwEnvPhaseRand[3] = 50;
	for (i = 0; i < 12; i++)
	{
		b = (BYTE)(98 - i * 80 / 12);
		sgabEnvColor0[i] = (BYTE)D2WinPaletteGetColor(b, (BYTE)(b + 25), b);
		b = (BYTE)(45 - i * 40 / 12);
		sgabEnvColor1[i] = (BYTE)D2WinPaletteGetColor(b, (BYTE)(b + 10), b);
		b = (BYTE)(25 - i * 24 / 12);
		sgabEnvColor2[i] = (BYTE)D2WinPaletteGetColor(b, (BYTE)(b + 5), b);
		b = (BYTE)(255 - i * 80 / 12);
		sgabEnvColorGrey[i] = (BYTE)D2WinPaletteGetColor(b, b, b);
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
		ArchiveFreeCel(sgahEnvRain[i]);
		sgahEnvRain[i] = 0;
	}
	for (i = 0; i < 4; i++)
	{
		ArchiveFreeCel(sgahEnvBubble[i]);
		sgahEnvBubble[i] = 0;
	}
}

void __fastcall EnvResetSplashesAndBubbles(void)
{
	FogDataArraysReset(sgptEnvSplashes);
	FogDataArraysReset(sgptEnvBubbles);
}

void __fastcall EnvStartLightning(BOOL fThunder)
{
	if (!sgfEnvStorm)
	{
		sgfEnvSecondFlash = 0;
		sgfEnvStorm = 1;
		sgnEnvLightning = 1;
		sgfEnvThunder = fThunder;
	}
}

void __fastcall EnvUpdateSplashes(void)
{
	BOOL fPerspective;
	ENVSPLASH *tSplash;
	int i;

	fPerspective = D2GfxGetPerspective();
	tSplash = (ENVSPLASH *)sgptEnvSplashes->pbElements;
	for (i = 0; i <= sgptEnvSplashes->nLastUsed; i++, tSplash++)
	{
		if (!tSplash->wSerial)
			continue;
		if (!fPerspective)
		{
			tSplash->nX -= sgnViewDX;
			tSplash->nY -= sgnViewDY;
		}
		if (--tSplash->nDelay > 0)
			continue;
		tSplash->nDelay = 2;
		if (++tSplash->nFrame >= sganEnvRainFrames[tSplash->nWhichRain])
			FogDataArraysFreeElement(sgptEnvSplashes, (DWORD)i << 16);
	}
}

void __fastcall EnvUpdateBubbles(void)
{
	BOOL fPerspective;
	ENVSPLASH *tSplash;
	int i;

	fPerspective = D2GfxGetPerspective();
	tSplash = (ENVSPLASH *)sgptEnvBubbles->pbElements;
	for (i = 0; i <= sgptEnvBubbles->nLastUsed; i++, tSplash++)
	{
		if (!tSplash->wSerial)
			continue;
		if (!fPerspective)
		{
			tSplash->nX -= sgnViewDX;
			tSplash->nY -= sgnViewDY;
		}
		if (--tSplash->nDelay > 0)
			continue;
		tSplash->nDelay = 2;
		if (++tSplash->nFrame >= sganEnvBubbleFrames[tSplash->nWhichRain])
			FogDataArraysFreeElement(sgptEnvBubbles, (DWORD)i << 16);
	}
}

void __fastcall EnvAddSplash(int nX, int nY, int nGameX, int nGameY)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	ENVSPLASH *tSplash;
	DWORD dwHandle;
	int nRow, nHalf, nDraw;

	hCtrlUnit = UnitGetPlayer();
#line 460
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	dwHandle = FogDataArraysAlloc(sgptEnvSplashes);
	if (dwHandle == (DWORD)-1)
		return;
	tSplash = (ENVSPLASH *)sgptEnvSplashes->pbElements + (short)((int)dwHandle >> 16);
	if (D2GfxGetPerspective())
	{
		tSplash->nX = (D2CommonSeedRand(ptSeed, 5) << 16) + nGameX;
		tSplash->nY = (D2CommonSeedRand(ptSeed, 5) << 16) + nGameY;
	}
	else
	{
		nRow = D2CommonSeedRand(ptSeed, 80);
		nHalf = nRow - 40;
		if (nHalf < 0)
			nHalf = -nHalf;
		nHalf = 80 - (int)((DWORD)nHalf << 1);
		nDraw = nHalf * 2 != 0 ? D2CommonSeedRand(ptSeed, nHalf * 2) : 0;
		tSplash->nX = nDraw - nHalf + nX;
		tSplash->nY = nRow + nY;
	}
	tSplash->nWhichRain = (D2CommonSeedNext(ptSeed) & 1) + 2;
#line 484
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
#line 502
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	dwHandle = FogDataArraysAlloc(sgptEnvBubbles);
	if (dwHandle == (DWORD)-1)
		return;
	tSplash = (ENVSPLASH *)sgptEnvBubbles->pbElements + (short)((int)dwHandle >> 16);
	if (D2GfxGetPerspective())
	{
		tSplash->nX = ((D2CommonSeedRand(ptSeed, 5) - 2) << 16) + nGameX;
		tSplash->nY = ((D2CommonSeedRand(ptSeed, 5) - 2) << 16) + nGameY;
	}
	else
	{
		nRow = D2CommonSeedRand(ptSeed, 80);
		nDist = nRow - 40;
		nHalf = nDist < 0 ? -nDist : nDist;
		nHalf = 80 - (int)((DWORD)nHalf << 1);
		nDraw = nHalf * 2 != 0 ? D2CommonSeedRand(ptSeed, nHalf * 2) : 0;
		tSplash->nX = nDraw - nHalf + nX;
		tSplash->nY = nY + nRow - 30;
	}
	tSplash->nFrame = 0;
	tSplash->nWhichRain = 2;
	tSplash->nDelay = 2;
}

BOOL __fastcall EnvTestLevelHasBubbles(void)
{
	UNIT *ptUnit;
	DWORD hLevel;
	BOOL fRet;

	ptUnit = UnitGetControlUnit();
	fRet = FALSE;
	if (ptUnit) {
		hLevel = D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(ptUnit));
		(void)D2CommonLvlTblsGetRain(hLevel);
		fRet = D2CommonLvlTblsGetMud(hLevel) != 0; }
	return fRet;
}

void __fastcall EnvUpdateWeather(void)
{
	UNIT *ptUnit;
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	DWORD hLevel;
	BOOL fRain, fBubbles;
	DWORD dwTick, dwPhase, dwFrames, dwLeft, dwDraw;
	int nTo, nAngle;

	ptUnit = UnitGetControlUnit();
	fRain = FALSE;
	fBubbles = FALSE;
	if (ptUnit)
	{
		DWORD hRoom = D2CommonUnitGetPathRoom(ptUnit);
		hLevel = D2CommonDungeonRoomGetLevelId(hRoom);
		fRain = D2CommonLvlTblsGetRain(hLevel) != 0;
		fBubbles = D2CommonLvlTblsGetMud(hLevel) != 0;
	}
	if (!fRain && sgfEnvRained)
	{
		if (sgptEnvParticles->nNumUsed)
			FogDataArraysReset(sgptEnvParticles);
		if (sgptEnvSplashes->nNumUsed)
			FogDataArraysReset(sgptEnvSplashes);
	}
	if (!fBubbles && sgfEnvBubbled && sgptEnvBubbles->nNumUsed)
		FogDataArraysReset(sgptEnvBubbles);
	sgfEnvRained = fRain;
	sgfEnvBubbled = fBubbles;
	dwTick = GameGetFrameNumber();
	hCtrlUnit = UnitGetPlayer();
#line 1003
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	if (dwTick <= sgdwEnvTick)
		return;
	sgdwEnvTick = dwTick;
	if (fRain)
	{
		EnvUpdateSplashes();
		dwPhase = sgdwEnvPhase;
		if (!sgdwEnvPhaseLeft)
		{
			dwPhase++;
			sgdwEnvPhase = dwPhase;
			if (dwPhase == 4)
			{
				dwPhase = 0;
				sgdwEnvPhase = 0;
			}
			dwFrames = sgadwEnvPhaseLen[dwPhase];
			if (sgadwEnvPhaseRand[dwPhase])
			{
				dwDraw = D2CommonSeedRand(ptSeed, sgadwEnvPhaseRand[dwPhase]);
				dwPhase = sgdwEnvPhase;
			}
			else
				dwDraw = 0;
			dwFrames += dwDraw;
			sgdwEnvPhaseFrames = dwFrames;
			sgdwEnvPhaseLeft = dwFrames;
			switch (dwPhase)
			{
			case 0:
				sgnEnvWanted = 0;
				break;
			case 1:
				sgdwEnvPeak = D2CommonSeedRand(ptSeed, 224) + 32;
				dwPhase = sgdwEnvPhase;
				dwFrames = sgdwEnvPhaseFrames;
				break;
			case 2:
				sgnEnvWanted = sgdwEnvPeak;
				sgfEnvStorm = D2CommonSeedRand(ptSeed, 2) & 1;
				dwPhase = sgdwEnvPhase;
				dwFrames = sgdwEnvPhaseFrames;
				break;
			case 3:
				sgfEnvStorm = 0;
				break;
			}
		}
		else
			dwFrames = sgdwEnvPhaseFrames;
		dwLeft = --sgdwEnvPhaseLeft;
		if (dwPhase == 1)
			sgnEnvWanted = (dwFrames - dwLeft) * sgdwEnvPeak / dwFrames;
		else if (dwPhase == 3)
			sgnEnvWanted = sgdwEnvPeak * dwLeft / dwFrames;
		sgflEnvRain = (float)((float)sgnEnvWanted * 0.00390625f);
		while (sgptEnvParticles->nNumUsed < sgnEnvWanted)
			EnvAddDrop(ptSeed);
		nTo = sgnEnvAngleTo;
		nAngle = sgnEnvAngle;
		if (nTo < nAngle)
		{
			nAngle -= 2;
			sgnEnvAngle = nTo > nAngle ? nTo : nAngle;
		}
		else if (nTo > nAngle)
		{
			nAngle += 2;
			sgnEnvAngle = nTo < nAngle ? nTo : nAngle;
		}
		if (!--sgnEnvTurn)
		{
			sgnEnvTurn = D2CommonSeedRand(ptSeed, 375) + 125;
			sgnEnvAngleTo = D2CommonSeedRand(ptSeed, 71) + 92;
		}
		if (sgfEnvStorm)
		{
			if (!--sgnEnvFlash)
				sgnEnvLightning = 1;
		}
		if (sgptEnvParticles->nNumUsed)
			EnvUpdateDrops(ptSeed);
	}
	else
		sgflEnvRain = 0;
	if (fBubbles)
		EnvUpdateBubbles();
}

static void __fastcall EnvAddDrop(D2SEED *ptSeed)
{
	ENVPARTICLE *ptParticle;
	DWORD dwHandle;
	DWORD dwColor;
	float flDepth;
	int nRows;

	dwHandle = FogDataArraysAlloc(sgptEnvParticles);
	if (dwHandle == (DWORD)-1)
		return;
	ptParticle = (ENVPARTICLE *)sgptEnvParticles->pbElements + (short)((int)dwHandle >> 16);
	ptParticle->fLanded = 0;
	ptParticle->nX = D2CommonSeedRand(ptSeed, 640);
	ptParticle->nYEnd = D2CommonSeedRand(ptSeed, 393) + 40;
	nRows = ptParticle->nYEnd + 20;
	ptParticle->nY = (nRows ? D2CommonSeedRand(ptSeed, nRows) : 0) - 20;
	ptParticle->nPhase = D2CommonSeedRand(ptSeed, 512);
	flDepth = (float)(ptParticle->nYEnd - 40) * (1.0f / 393.0f);
	if (sgf1012eb80)
	{
		dwColor = D2CommonSeedRand(ptSeed, 12);
		ptParticle->bColor = sgabEnvColorGrey[dwColor];
		ptParticle->bAlpha = 255;
		ptParticle->nLinger = 25;
		ptParticle->nSpeed = 2 - (int)(__int64)(flDepth * -4.0f);
		return;
	}
	dwColor = D2CommonSeedRand(ptSeed, 12);
	switch ((DWORD)D2CommonEnvGetCycleValue(ghAct))
	{
	case 2:
		ptParticle->bColor = sgabEnvColor2[dwColor];
		ptParticle->bAlpha = 255;
		break;
	case 1:
	case 3:
		ptParticle->bColor = sgabEnvColor1[dwColor];
		ptParticle->bAlpha = 255;
		break;
	case 0:
		ptParticle->bColor = sgabEnvColor0[dwColor];
		ptParticle->bAlpha = 127;
		break;
	}
	ptParticle->nLength = 4 - (int)(__int64)(flDepth * -8.0f);
	ptParticle->nSpeed = 15 - (int)(__int64)(flDepth * -15.0f);
	ptParticle->nLinger = 3;
}

static void __fastcall EnvUpdateDrops(D2SEED *ptSeed)
{
	ENVPARTICLE *ptParticle;
	float          flSpeed;
	int i, nDX, nDY;

	ptParticle = (ENVPARTICLE *)sgptEnvParticles->pbElements;
	for (i = 0; i <= sgptEnvParticles->nLastUsed; i++, ptParticle++)
	{
		if (!ptParticle->wSerial)
			continue;
		flSpeed = (float)(int)(__int64)(ptParticle->nSpeed
			* (sgf1012eb80 ? 1.0f : sgflEnvRain * 0.15f + 0.85f));
		nDX = (int)(__int64)((ENVX87)FogCosine(sgnEnvAngle) * flSpeed);
		nDY = (int)(__int64)((ENVX87)FogSine(sgnEnvAngle) * flSpeed);
		ptParticle->nY += nDY - sgnViewDY;
		if (ptParticle->nY > ptParticle->nYEnd)
			ptParticle->fLanded = 1;
		if (ptParticle->fLanded)
		{
			if (!ptParticle->nLinger)
			{
				FogDataArraysFreeElement(sgptEnvParticles, (DWORD)i << 16);
				if (sgptEnvParticles->nNumUsed < sgnEnvWanted)
					EnvAddDrop(ptSeed);
			}
			else
			{
				ptParticle->nSpeed = 0;
				nDX = 0;
				ptParticle->nLinger--;
			}
		}
		if (!ptParticle->wSerial)
			continue;
		if (sgf1012eb80 && !ptParticle->fLanded)
			nDX += (int)(__int64)((ENVX87)FogSine(((sgdwEnvSteps << 9) / 25 + ptParticle->nPhase) & 511)
				* 2.0f);
		ptParticle->nX = ptParticle->nX - sgnViewDX + nDX;
		if (ptParticle->nX >= 640)
			ptParticle->nX -= 640;
		if (ptParticle->nX < 0)
			ptParticle->nX += 640;
	}
	sgdwEnvSteps++;
}

void __fastcall EnvDrawWeather(void)
{
	UNIT *ptUnit;
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	ENVPARTICLE *ptParticle;
	DWORD hLevel;
	DWORD dwInst;
	BOOL fRain;
	int nSplit, nLeft, nRight;
	int i, nX, nY, nX2, nY2, nRows, nDX, nDY;

	ptUnit = UnitGetControlUnit();
	fRain = FALSE;
	if (ptUnit)
	{
		hLevel = D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(ptUnit));
		fRain = D2CommonLvlTblsGetRain(hLevel) != 0;
		(void)D2CommonLvlTblsGetMud(hLevel);
	}
	hCtrlUnit = UnitGetPlayer();
#line 1047
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	if (sgfEnvStorm && sgnEnvLightning)
	{
		if (--sgnEnvLightning == 0)
		{
			if (!sgfEnvSecondFlash)
			{
				sgnEnvFlash = 3;
				sgfEnvSecondFlash = 1;
			}
			else
			{
				nX = D2CommonSeedRand(ptSeed, 1500) + 500;
				sgfEnvSecondFlash = 0;
				sgnEnvFlash = nX;
				if (sgfEnvThunder)
				{
					dwInst = SoundInstCreateOrReuse(195, NULL, D2CommonSeedRand(ptSeed, 50) + 25, 0, 0);
					if (dwInst)
					{
						nY = D2CommonSeedRand(ptSeed, 400);
						SoundInstSetHandlePlace(dwInst, D2CommonSeedRand(ptSeed, 400) - 200, nY - 200, 0);
					}
				}
				else
					sgfEnvThunder = 1;
			}
		}
		if (sgdwFramesPerSecond >= 10)
		{
			nSplit = ScrollGetSplit();
			nLeft = 0;
			nRight = 640;
			if (nSplit == -160)
				nRight = 320;
			else if (nSplit == 160)
				nLeft = 320;
			D2gfxScaleFillSpan(nLeft, 0, nRight, 433, 255, 5);
			return;
		}
	}
	if (!fRain || !sgptEnvParticles->nNumUsed)
		return;
	nSplit = ScrollGetSplit();
	nLeft = 0;
	nRight = 640;
	if (nSplit == -160)
		nRight = 320;
	else if (nSplit == 160)
		nLeft = 320;
	ptParticle = (ENVPARTICLE *)sgptEnvParticles->pbElements;
	for (i = 0; i <= sgptEnvParticles->nLastUsed; i++, ptParticle++)
	{
		if (!ptParticle->wSerial)
			continue;
		if (sgf1012eb80)
		{
			nX = ptParticle->nX;
			if (nX < nLeft || nX >= nRight)
				continue;
			nY = ptParticle->nY;
			if (nY < 0 || nY >= 433)
				continue;
			D2gfxScaleDrawLine(nX - 1, nY, nX + 1, nY, ptParticle->bColor, ptParticle->bAlpha);
			nY = ptParticle->nY;
			nX = ptParticle->nX;
			D2gfxScaleDrawLine(nX, nY - 1, nX, nY + 1, ptParticle->bColor, ptParticle->bAlpha);
		}
		else if (ptParticle->fLanded)
		{
			nX = ptParticle->nX;
			if (nX < nLeft || nX >= nRight)
				continue;
			nY = ptParticle->nY;
			if (nY < 0 || nY >= 433)
				continue;
			D2gfxScaleDrawLine(nX, nY, nX, nY, ptParticle->bColor, ptParticle->bAlpha);
		}
		else
		{
			nDX = (int)(__int64)((ENVX87)FogCosine(sgnEnvAngle) * ptParticle->nLength);
			nDY = (int)(__int64)((ENVX87)FogSine(sgnEnvAngle) * ptParticle->nLength);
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
			if (nX < nLeft || nX >= nRight || nY < 0 || nY >= 433)
			{
				if (nX2 < nLeft || nX2 >= nRight || nY2 < 0 || nY2 >= 433)
					continue;
			}
			D2gfxScaleDrawLine(nX, nY, nX2, nY2, ptParticle->bColor, ptParticle->bAlpha);
		}
	}
}

void __fastcall EnvDrawCelArray(DATAARRAY *ptArray, HCELFILE *phCelFiles)
{
	D2CELCONTEXT tContext;
	ENVSPLASH *tSplash;
	BOOL fPerspective;
	int nSplit, nShift, nLeft, nRight;
	int i, nX, nY, nDrawX, nDrawY;

	fPerspective = D2GfxGetPerspective();
	nSplit = ScrollGetSplit();
	nLeft = 0;
	nRight = 640;
	nShift = 0;
	if (nSplit == -160)
	{
		nShift = nSplit;
		nRight = 320;
	}
	else if (nSplit == 160)
	{
		nShift = nSplit;
		nLeft = 320;
	}
	for (i = 0; i < 18; i++)
		((DWORD *)&tContext)[i] = 0;
	tSplash = (ENVSPLASH *)ptArray->pbElements;
	for (i = 0; i <= ptArray->nLastUsed; i++, tSplash++)
	{
		if (!tSplash->wSerial)
			continue;
		if (fPerspective)
		{
			if (D2gfxScaleTestPerspectiveRange(tSplash->nX, tSplash->nY))
			{
				D2gfxScaleProjectPoint(tSplash->nX, tSplash->nY, 0, &nX, &nY);
				nX += nShift;
				if (nX >= nLeft && nX < nRight && nY >= 0 && nY < 433)
				{
					tContext.hCelFile = phCelFiles[tSplash->nWhichRain];
					tContext.dwFrame = tSplash->nFrame;
					if (D2gfxScaleDrawCel(&tContext, nX, nY, -1, 3, 0))
						continue;
				}
			}
			FogDataArraysFreeElement(ptArray, (DWORD)i << 16);
		}
		else
		{
			nDrawX = tSplash->nX + nShift;
			nDrawY = tSplash->nY;
			if (nDrawX < nLeft || nDrawX >= nRight || nDrawY < 0 || nDrawY >= 433)
				continue;
			tContext.hCelFile = phCelFiles[tSplash->nWhichRain];
			tContext.dwFrame = tSplash->nFrame;
			D2gfxScaleDrawCel(&tContext, nDrawX, nDrawY, -1, 3, 0);
		}
	}
}

void __fastcall EnvDrawSplashesAndBubbles(void)
{
	if (sgptEnvSplashes->nNumUsed)
		EnvDrawCelArray(sgptEnvSplashes, sgahEnvRain);
	if (sgptEnvBubbles->nNumUsed)
		EnvDrawCelArray(sgptEnvBubbles, sgahEnvBubble);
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
	if (sgnEnvPeriodTextFrames)
	{
		D2gfxScaleDrawText(20, 50, "%s", sgaszEnvPeriod[(DWORD)D2CommonEnvGetCycle(ghAct)]);
		sgnEnvPeriodTextFrames--;
	}
	if (sgnEnvCycleTextFrames)
	{
		D2gfxScaleDrawText(20, 65, "Env Cycle = %i", D2CommonEnvGetCycleTime(ghAct));
		sgnEnvCycleTextFrames--;
	}
}

void __fastcall EnvInitStub(void)
{
}

void __fastcall EnvShutdownStub(void)
{
}

static void __fastcall sDeadReferences(void)
{
	EnvUpdateDrops(0);
}
