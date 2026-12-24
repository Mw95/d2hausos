/* The statement logic of SoundChanCreate, SoundChanStopAll and SoundChanStop follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Sound\\SoundChan.cpp"
#include "../D2Client.h"
#include "D2Macros.h"
void __fastcall SoundChanSendCodeCheck(void);
static SOUNDCHANNEL *SoundChanTake(SOUNDINST *ptInst, DWORD dwFlags);

int sgnSoundChanEnviron = -1;
SOUNDCHANNEL sgatSoundChannels[16] = { 0 };
LONG sglSoundChanLock = 0;
BOOL sgfSoundChannelsActive = 0;
DWORD gdwPathTargetIds = 0;

void __fastcall SoundChanReleaseInst(SOUNDCHANNEL *ptChannel);
BOOL __fastcall SoundChanRecreateForMixer(int nMixer);

static __inline void __fastcall SoundChanShutdown(void);
static __inline BOOL __fastcall SoundChanCreate(int nMixer);

typedef long double SOUNDCHANX87;

BOOL __fastcall SoundChanReadHeaderWave(SOUNDHEADER *ptHeader)
{
	DWORD dwSize;
	WAVEFORMATEX tFormat;
	void *pbSamples;

#line 86
	D2ASSERT(ptHeader->eDataState == ESOUNDDATASTATE_LOADED);
	dwSize = ptHeader->dwWaveSize;
	pbSamples = D2SoundUtilParseWave(ptHeader->pbWaveData, &dwSize, &tFormat);
	if (pbSamples && tFormat.wBitsPerSample == 16 && tFormat.nSamplesPerSec == 22050)
	{
		ptHeader->pSamples = pbSamples;
		ptHeader->dwSamplesSize = dwSize;
		ptHeader->Stereo = tFormat.nChannels == 2;
		return TRUE;
	}
	ptHeader->bUnplayable = 1;
	return FALSE;
}

void __fastcall SoundChanSetEnviron(int eSoundEnviron)
{
	SOUNDENVIRON *ptEnviron;

	if (eSoundEnviron == sgnSoundChanEnviron)
		return;
	ptEnviron = SoundHdrGetEnviron(eSoundEnviron);
	if ((D2SoundGetSoundMixer() == 2 || !eSoundEnviron) && D2SoundIsEaxWanted())
	{
		SOUNDENVIRONBLOCK tBlock;

		tBlock.dwEnviron = ptEnviron->dwEAXEnviron;
		tBlock.flEnvSize = ptEnviron->nEAXEnvSize * 0.001f;
		tBlock.flEnvDiff = ptEnviron->nEAXEnvDiff * 0.001f;
		tBlock.dwRoomVol = ptEnviron->dwEAXRoomVol;
		tBlock.dwRoomHF = ptEnviron->dwEAXRoomHF;
		tBlock.flDecayTime = ptEnviron->nEAXDecayTime * 0.001f;
		tBlock.flDecayHF = ptEnviron->nEAXDecayHF * 0.001f;
		tBlock.dwReflect = ptEnviron->dwEAXReflect;
		tBlock.flReflectDelay = ptEnviron->nEAXReflectDelay * 0.001f;
		tBlock.dwReverb = ptEnviron->dwEAXReverb;
		tBlock.flRevDelay = ptEnviron->nEAXRevDelay * 0.001f;
		tBlock.flRoomRoll = ptEnviron->nEAXRoomRoll * 0.001f;
		tBlock.flAirAbsorb = ptEnviron->nEAXAirAbsorb * 0.001f;
		((LONG (__fastcall *)(SOUNDENVIRONBLOCK *))D2SoundSetEnvironment)(&tBlock);
	}
	sgnSoundChanEnviron = eSoundEnviron;
}

SOUNDCHANNEL * __fastcall SoundChanPlayInst(SOUNDINST *ptInst)
{
	SOUNDHEADER *ptFirst;
	SOUNDHEADER *ptHeader;
	SOUNDCHANNEL *ptChannel;
	SOUNDCHANNEL *ptFound;
	DWORD dwFlags;
	char szPath[MAX_SOUND_PATH];

	ptFirst = SoundHdrGet(ptInst->nSound);
	if (!(ptInst->dwFlags & 1))
		ptInst->nSound = SoundHdrRollGroupSound(ptInst->nSound);
	ptFound = SoundChannelFind(ptInst->nSound);
	if (ptFound && !ptFound->ptInst->dwStopped && ptInst->dwStartTick - ptFound->ptInst->dwStartTick < 2 && ptFound->ptInst->bPriority >= ptInst->bPriority)
		return NULL;
	ptHeader = SoundHdrGet(ptInst->nSound);
	ptFirst->nPrevPlayed = ptFirst->nLastPlayed;
	ptFirst->nLastPlayed = ptInst->nSound;
	SoundChanSendCodeCheck();
	if (!ptHeader->Stream && ptHeader->eDataState != ESOUNDDATASTATE_LOADED)
	{
		SoundHdrLoadWave(ptInst->nSound, !ptHeader->AsyncOnly, 0);
		if (ptHeader->eDataState != ESOUNDDATASTATE_LOADED)
			return NULL;
	}
	if (ptHeader->bUnplayable)
		return NULL;

	dwFlags = 0;
	if (ptHeader->Stereo)
		dwFlags = 1;
	if (!(dwFlags & 1))
	{
		if (D2SoundGetSoundMixer() == 1)
			dwFlags |= 2;
		if (D2SoundGetSoundMixer() == 2)
			dwFlags |= 6;
	}

	ptChannel = SoundChanTake(ptInst, dwFlags);
	if (!ptChannel)
		return NULL;

	D2SoundSmpReset(ptChannel->ptSample);
	if (!ptHeader->Stream)
	{
		D2SoundSmpSetLoop(ptChannel->ptSample, ptHeader->Loop);
		if (ptHeader->bNumBlocks == 1)
			D2SoundSmpSetLoopBlockStart(ptChannel->ptSample, ptHeader->adwBlocks[0] * 2);
		if (!D2SoundSmpSetWave(ptChannel->ptSample, ptHeader->pbWaveData, ptHeader->dwWaveSize))
			return NULL;
	}
	ptChannel->ptInst = ptInst;
	if (dwFlags & 4)
		D2SoundSmpSetReverbLevel(ptChannel->ptSample, ptHeader->Reverb ? 1.0f : 0.0f);
	ptChannel->nVolume = -1;
	ptChannel->flReverbMix = 0.0f;
	memset(ptChannel->afPos, 0, sizeof(ptChannel->afPos));
	SoundChanUpdateSample(ptChannel);
	if (!ptHeader->Stream)
	{
		if (!D2SoundSmpPlay(ptChannel->ptSample))
		{
			ptChannel->ptInst = NULL;
			return NULL;
		}
	}
	else
	{
		SoundHdrWriteFilename(ptInst->nSound, szPath);
		if (!D2SoundSmpPlayStream(ptChannel->ptSample, szPath, ptInst->dwStreamStart, ptHeader->Loop))
		{
			ptChannel->ptInst = NULL;
			return NULL;
		}
	}
	return ptChannel;
}

static __inline DWORD SoundChanScramble(DWORD dwValue)
{
	return MAKELONG(LOWORD(dwValue), HIWORD(dwValue) ^ LOWORD(dwValue));
}

void __fastcall SoundChanSendCodeCheck(void)
{
	DWORD adwFirst[2];
	DWORD adwSecond[2];

	if (!(gdwPathTargetIds & 16384))
		return;
	gdwPathTargetIds = 0;
	if (gnGameType != 2 && gnGameType != 3)
		return;
	__try
	{
		adwFirst[0] = *(DWORD *)D2NetGetSendToServer();
		adwSecond[0] = *(DWORD *)D2NetGetServerGetValue();
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		adwFirst[0] = 305419896;
		adwSecond[0] = 0x90abcdef;
	}
	__try
	{
		adwFirst[1] = *(DWORD *)D2WinFontGetSetHoverText();
		adwSecond[1] = *(DWORD *)D2WinFontGetGetTextSize();
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		adwFirst[1] = 305419896;
		adwSecond[1] = 0x90abcdef;
	}
	MsgSendCommandFourDwords(101, SoundChanScramble(adwFirst[0]), SoundChanScramble(adwSecond[0]), SoundChanScramble(adwFirst[1]), SoundChanScramble(adwSecond[1]));
}

static SOUNDCHANNEL *SoundChanTake(SOUNDINST *ptInst, DWORD dwFlags)
{
	SOUNDCHANNEL *ptChannel;
	SOUNDCHANNEL *ptLowest;
	int i;

	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		ptChannel = &sgatSoundChannels[i];
		if (!ptChannel->ptInst && ptChannel->dwFlags == dwFlags && !D2SoundSmpIsPlaying(ptChannel->ptSample))
			return ptChannel;
	}
	ptLowest = NULL;
	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		if (sgatSoundChannels[i].dwFlags == dwFlags && sgatSoundChannels[i].ptInst && (!ptLowest || SoundInstTestOrderedBefore(ptLowest->ptInst, sgatSoundChannels[i].ptInst, TRUE, TRUE)))
			ptLowest = &sgatSoundChannels[i];
	}
	if (!ptLowest || !SoundInstTestOrderedBefore(ptInst, ptLowest->ptInst, FALSE, FALSE))
		return NULL;
	SoundChanStop(ptLowest);
	return ptLowest;
}

void __fastcall SoundChanReleaseInst(SOUNDCHANNEL *ptChannel)
{
	if (ptChannel->ptInst)
	{
		ptChannel->ptInst->dwPlayState = 2;
		ptChannel->ptInst->hChannel = NULL;
		ptChannel->ptInst = NULL;
	}
}

void __fastcall SoundChanStop(SOUNDCHANNEL *ptChannel)
{
	DWORD dwPosition;

	if (ptChannel->ptSample)
	{
		if (ptChannel->ptInst)
		{
			dwPosition = D2SoundSmpGetStreamPosition(ptChannel->ptSample);
			ptChannel->ptInst->dwStreamPosition = dwPosition;
		}
		D2SoundSmpStop(ptChannel->ptSample);
	}
	SoundChanReleaseInst(ptChannel);
}

void __fastcall SoundChanStopAll(void)
{
	int i;
	struct IDirectSound *ptSound;

	ptSound = D2SoundGetDirectSound();
	if (!ptSound)
		return;
	D2SoundSmpSetMasterVolume(0);
	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
		SoundChanStop(&sgatSoundChannels[i]);
	D2SoundSmpSetMasterVolume(255);
}

void __fastcall SoundChanUpdateSample(SOUNDCHANNEL *ptChannel)
{
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;
	float flNear;
	float flFar;
	int nVolume;
	int nLevel;
	int nBias;
	DWORD dwMixer;
	int eSound;
	float flDistance;
	float flX;
	float flY;
	float flZ;
	float *pflPos;

	ptInst = ptChannel->ptInst;
#line 537
	D2ASSERT(ptChannel->ptInst);
	pflPos = ptInst->afPos;
	ptHeader = SoundHdrGet(ptInst->nSound);
	flNear = SoundHdrGetFalloffNear(ptInst->nSound);
	flFar = SoundHdrGetFalloffFar(ptInst->nSound);
	nLevel = ptInst->nVolume;
	if (ptHeader->MusicVol)
		nLevel = (int)D2SoundGetMusicVolume() * nLevel / 100;
	nVolume = (int)D2SoundGetMasterVolume() * nLevel / 100;
	if (sgnSoundInst1011ae60 != 100)
	{
		eSound = ptInst->nSound;
		if (!(eSound >= 4657 && eSound <= 4698) && !(eSound >= 52 && eSound <= 71) && !(eSound >= 1 && eSound <= 15))
			nVolume = sgnSoundInst1011ae60 * nVolume / 100;
	}
	if (sgnSoundInst1011ae64 != 100 && !ptHeader->Solo)
		nVolume = sgnSoundInst1011ae64 * nVolume / 100;
	if (sgfSoundChannelsActive)
	{
		dwMixer = D2SoundGetSoundMixer();
		if ((dwMixer == 1 || dwMixer == 2) && D2SoundGetPositionalBias() != 50)
		{
			nBias = ((int)D2SoundGetPositionalBias() * 2 - 100) / 3;
			if (ptChannel->ptSample && nBias > 0)
				nVolume = (255 - nBias * 255 / 50) * nVolume / 255;
			if ((ptChannel->dwFlags & 2) && nBias < 0)
				nVolume = (nBias * 255 / 50 + 255) * nVolume / 255;
		}
	}
	if (nVolume == ptChannel->nVolume && ptInst->flReverbMix == ptChannel->flReverbMix && !memcmp(pflPos, ptChannel->afPos, sizeof(ptInst->afPos)))
		return;

	nLevel = nVolume;
	flDistance = SoundSongCalcDistance(pflPos[0], pflPos[1]);
	if (flDistance > flNear)
		nLevel = (int)(__int64)((flFar - flDistance) * nVolume / (flFar - flNear));
	nLevel = ptHeader->Volume * nLevel / 255;
	flX = pflPos[0] * 0.003125f;
	flY = pflPos[1] * 0.003125f;
	flZ = pflPos[2] * 0.003125f;
	if (!ptChannel->dwFlags)
	{
		int nHeard;
		int nPan;

		D2SoundUtilCalcVolumePan(&nHeard, &nPan, flX, flY, flZ);
		D2SoundSmpSetPan(ptChannel->ptSample, nPan);
		nLevel = nHeard * nLevel / 255;
	}
	if (ptChannel->dwFlags & 2)
		D2SoundSmpSetPosition(ptChannel->ptSample, flX, flY, flZ);
	D2SoundSmpSetReverbMix(ptChannel->ptSample, ptInst->flReverbMix);
	D2SoundSmpSetVolume(ptChannel->ptSample, nLevel);
	memcpy(ptChannel->afPos, pflPos, sizeof(ptChannel->afPos));
	ptChannel->nVolume = nVolume;
	ptChannel->flReverbMix = ptInst->flReverbMix;
}

BOOL __fastcall SoundChanGetActive(void)
{
	return sgfSoundChannelsActive;
}
extern BOOL __cdecl SoundChanIsActive(void); /* STAND-IN: __inline copy (extern + __inline = SELECT_ANY COMDAT: ICF does not fold it with GetActive, 1.04b keeps both) */
__inline BOOL __cdecl SoundChanIsActive(void)
{
	return sgfSoundChannelsActive;
}

void __fastcall SoundChanReleaseFinished(void)
{
	int i;

	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		if (sgatSoundChannels[i].ptInst && !SoundHdrGet(sgatSoundChannels[i].ptInst->nSound)->Loop && !D2SoundSmpIsPlaying(sgatSoundChannels[i].ptSample))
		{
			if (D2SoundSmpIsStream(sgatSoundChannels[i].ptSample))
				SoundChanStop(&sgatSoundChannels[i]);
			else
				SoundChanReleaseInst(&sgatSoundChannels[i]);
		}
	}
}

DWORD __fastcall SoundChanGetStreamPosition(SOUNDCHANNEL *ptChannel)
{
	return D2SoundSmpGetStreamPosition(ptChannel->ptSample);
}

static __inline void __fastcall SoundChanShutdown(void)
{
	int i;

	if (!sgfSoundChannelsActive)
		return;
	SoundChanStopAll();
	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		D2SoundSmpFree(sgatSoundChannels[i].ptSample);
		sgatSoundChannels[i].ptSample = NULL;
	}
	sgfSoundChannelsActive = FALSE;
}

static __inline BOOL __fastcall SoundChanCreate(int nMixer)
{
	struct D2SAMPLE *ptSample;
	int i;
	struct IDirectSound *ptSound;

	ptSound = D2SoundGetDirectSound();
	if (!ptSound)
		return FALSE;
#line 248
	D2ASSERT(!sgfSoundChannelsActive);
	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		sgatSoundChannels[i].dwFlags = 0;
		if (i < NUM_SOUNDCHANNELS_STEREO)
			sgatSoundChannels[i].dwFlags = 1;
		else if (nMixer == 1)
			sgatSoundChannels[i].dwFlags = 2;
		else if (nMixer == 2)
			sgatSoundChannels[i].dwFlags = 6;
		else
			sgatSoundChannels[i].dwFlags = 0;
		ptSample = D2SoundSmpCreate(sgatSoundChannels[i].dwFlags);
		sgatSoundChannels[i].ptSample = ptSample;
		if (!ptSample)
		{
			SoundChanShutdown();
			return FALSE;
		}
	}
	SoundChanSetEnviron(0);
	sgfSoundChannelsActive = TRUE;
	return TRUE;
}

BOOL __fastcall SoundChanRecreateForMixer(int nMixer)
{
	if (nMixer == 1)
	{
		if (!D2SoundIs3D())
			return FALSE;
	}
	if (nMixer == 2)
	{
		if (!D2SoundIsEaxWanted())
			return FALSE;
	}
	SoundChanShutdown();
	if (!SoundChanCreate(nMixer))
		return FALSE;
	if (D2SoundGetSoundMixer() != nMixer)
		D2SoundSetSoundMixer(nMixer);
	return TRUE;
}

DWORD __fastcall SoundChanGetMixer(void)
{
	return D2SoundGetSoundMixer();
}

void __fastcall SoundChanInit(void)
{
	if (!SoundChanRecreateForMixer(SoundChanGetMixer()))
		SoundChanRecreateForMixer(0);
}

void __fastcall SoundChanShutdownForHdr(void)
{
	int i;

	if (!sgfSoundChannelsActive)
		return;
	SoundChanStopAll();
	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		D2SoundSmpFree(sgatSoundChannels[i].ptSample);
		sgatSoundChannels[i].ptSample = NULL;
	}
	sgfSoundChannelsActive = FALSE;
}

void __fastcall SoundChanNothingSecond(void)
{
}

void __fastcall SoundChanNothingFirst(void)
{
}

BOOL __fastcall SoundChanIs3D(void)
{
	if (!sgfSoundChannelsActive)
		return FALSE;
	return D2SoundIs3D();
}

BOOL __fastcall SoundChanIsEaxWanted(void)
{
	if (!sgfSoundChannelsActive)
		return FALSE;
	return D2SoundIsEaxWanted();
}

BOOL __cdecl SoundChanTestMixer3D(void)
{
	DWORD dwMixer;

	if (!sgfSoundChannelsActive)
		return FALSE;
	dwMixer = SoundChanGetMixer();
	if (dwMixer == 1 || dwMixer == 2)
		return TRUE;
	return FALSE;
}

BOOL __fastcall SoundChanTestMixerEax(void)
{
	if (!sgfSoundChannelsActive)
		return FALSE;
	return SoundChanGetMixer() == 2;
}

BOOL __fastcall SoundChanToggle3D(void)
{
	BOOL fDone;
	DWORD dwMixer;
	int nMixer;

	if (!sgfSoundChannelsActive || sglSoundChanLock)
		return FALSE;
	InterlockedIncrement(&sglSoundChanLock);
	dwMixer = SoundChanGetMixer();
	nMixer = dwMixer == 0;
	D2SoundSmpFadeOutMaster(180);
	fDone = SoundChanRecreateForMixer(nMixer);
	if (!fDone)
		SoundChanRecreateForMixer(dwMixer);
	D2SoundSmpSetMasterVolume(255);
	InterlockedDecrement(&sglSoundChanLock);
	return fDone;
}

BOOL __fastcall SoundChanToggleEax(void)
{
	BOOL fDone;
	DWORD dwMixer;
	int nMixer;

	if (!sgfSoundChannelsActive || sglSoundChanLock)
		return FALSE;
	InterlockedIncrement(&sglSoundChanLock);
	dwMixer = SoundChanGetMixer();
	nMixer = (dwMixer != 2) + 1;
	D2SoundSmpFadeOutMaster(180);
	fDone = SoundChanRecreateForMixer(nMixer);
	if (!fDone)
		SoundChanRecreateForMixer(dwMixer);
	D2SoundSmpSetMasterVolume(255);
	InterlockedDecrement(&sglSoundChanLock);
	return fDone;
}

SOUNDCHANNEL * __fastcall SoundChannelFind(int eSound)
{
	SOUNDCHANNEL *ptFound;
	int i;

	if (!sgfSoundChannelsActive)
		return NULL;
	ptFound = NULL;
	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		if (D2SoundSmpIsPlaying(sgatSoundChannels[i].ptSample) && sgatSoundChannels[i].ptInst && sgatSoundChannels[i].ptInst->nSound == eSound && (!ptFound || sgatSoundChannels[i].ptInst->dwStartTick < ptFound->ptInst->dwStartTick))
			ptFound = &sgatSoundChannels[i];
	}
	return ptFound;
}

BOOL __fastcall SoundChanIsBufferPlaying(SOUNDCHANNEL *ptChannel)
{
	if (!ptChannel || !ptChannel->ptSample)
		return FALSE;
	return D2SoundSmpIsBufferPlaying(ptChannel->ptSample);
}
