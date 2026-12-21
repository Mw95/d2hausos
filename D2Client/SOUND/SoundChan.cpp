#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Sound\\SoundChan.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

int sgnSoundChanEnviron = -1;
SOUNDCHANNEL sgatSoundChannels[16] = { 0 };
LONG sglSoundChanLock = 0;
BOOL sgfSoundChannelsActive = 0;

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

#line 85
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
		((LONG (__fastcall *)(SOUNDENVIRONBLOCK *))D2SoundSetEnvironmentRaw)(&tBlock);
	}
	sgnSoundChanEnviron = eSoundEnviron;
}

static SOUNDCHANNEL *SoundChanTake(SOUNDINST *ptInst, DWORD dwFlags)
{
	SOUNDCHANNEL *ptChannel;
	SOUNDCHANNEL *ptLowest;
	int i;

	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		ptChannel = &sgatSoundChannels[i];
		if (!ptChannel->ptInst && ptChannel->dwFlags == dwFlags && !((BOOL (__fastcall *)(struct D2SAMPLE *))D2SoundSmpIsPlayingRaw)(ptChannel->ptSample))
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
		if (!((BOOL (__fastcall *)(struct D2SAMPLE *, void *, DWORD))D2SoundSmpSetWaveRaw)((ptChannel->ptSample), (ptHeader->pbWaveData), (ptHeader->dwWaveSize)))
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
		if (!((BOOL (__fastcall *)(struct D2SAMPLE *))D2SoundSmpPlayRaw)(ptChannel->ptSample))
		{
			ptChannel->ptInst = NULL;
			return NULL;
		}
	}
	else
	{
		SoundHdrWriteFilename(ptInst->nSound, szPath);
		if (!((BOOL (__fastcall *)(struct D2SAMPLE *, const char *, DWORD, BOOL))D2SoundSmpPlayStreamRaw)((ptChannel->ptSample), (szPath), (ptInst->dwStreamStart), (ptHeader->Loop)))
		{
			ptChannel->ptInst = NULL;
			return NULL;
		}
	}
	return ptChannel;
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

#line 266
void __fastcall SoundChanNothingFirst(void)
{
}

#line 240
void __fastcall SoundChanStop(SOUNDCHANNEL *ptChannel)
{
	if (ptChannel->ptSample)
	{
		if (ptChannel->ptInst)
			ptChannel->ptInst->dwStreamPosition = D2SoundSmpGetStreamPosition(ptChannel->ptSample);
		D2SoundSmpStop(ptChannel->ptSample);
	}
	SoundChanReleaseInst(ptChannel);
}

void __fastcall SoundChanStopAll(void)
{
	int i;

	if (!D2SoundGetDirectSound())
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
#line 479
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
		if (!(eSound >= 4656 && eSound <= 4697) && !(eSound >= 52 && eSound <= 71) && !(eSound >= 1 && eSound <= 15))
			nVolume = sgnSoundInst1011ae60 * nVolume / 100;
	}
	if (sgnSoundInst1011ae64 != 100 && !ptHeader->Solo)
		nVolume = sgnSoundInst1011ae64 * nVolume / 100;
	if (sgfSoundChannelsActive)
	{
		dwMixer = D2SoundGetSoundMixer();
		if ((dwMixer == 1 || dwMixer == 2) && (int)D2SoundGetPositionalBias() != 50)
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

		D2SoundUtilCalcVolumePan(flX, flY, flZ, &nHeard, &nPan);
		((HRESULT (__fastcall *)(struct D2SAMPLE *, int))D2SoundSmpSetPanRaw)((ptChannel->ptSample), (nPan));
		nLevel = nHeard * nLevel / 255;
	}
	if (ptChannel->dwFlags & 2)
		D2SoundSmpSetPosition(ptChannel->ptSample, flX, flY, flZ);
	D2SoundSmpSetReverbMix(ptChannel->ptSample, ptInst->flReverbMix);
	((HRESULT (__fastcall *)(struct D2SAMPLE *, int))D2SoundSmpSetVolumeRaw)((ptChannel->ptSample), (nLevel));
	memcpy(ptChannel->afPos, pflPos, sizeof(ptChannel->afPos));
	ptChannel->nVolume = nVolume;
	ptChannel->flReverbMix = ptInst->flReverbMix;
}

BOOL __fastcall SoundChanGetActive(void)
{
	return sgfSoundChannelsActive;
}
extern BOOL __cdecl SoundChanIsActive(void);
__inline BOOL __cdecl SoundChanIsActive(void)
{
	return sgfSoundChannelsActive;
}

void __fastcall SoundChanReleaseFinished(void)
{
	int i;

	for (i = 0; i < NUM_SOUNDCHANNELS; i++)
	{
		if (sgatSoundChannels[i].ptInst && !SoundHdrGet(sgatSoundChannels[i].ptInst->nSound)->Loop && !((BOOL (__fastcall *)(struct D2SAMPLE *))D2SoundSmpIsPlayingRaw)(sgatSoundChannels[i].ptSample))
		{
			if (((BOOL (__fastcall *)(struct D2SAMPLE *))D2SoundSmpIsStreamRaw)(sgatSoundChannels[i].ptSample))
				SoundChanStop(&sgatSoundChannels[i]);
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
	int i;

	if (!D2SoundGetDirectSound())
		return FALSE;
#line 196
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
		sgatSoundChannels[i].ptSample = (struct D2SAMPLE *)D2SoundSmpCreate(sgatSoundChannels[i].dwFlags);
		if (!sgatSoundChannels[i].ptSample)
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
	if ((int)D2SoundGetSoundMixer() != nMixer)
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

#line 270
void __fastcall SoundChanNothingSecond(void)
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
		if (((BOOL (__fastcall *)(struct D2SAMPLE *))D2SoundSmpIsPlayingRaw)(sgatSoundChannels[i].ptSample) && sgatSoundChannels[i].ptInst && sgatSoundChannels[i].ptInst->nSound == eSound && (!ptFound || sgatSoundChannels[i].ptInst->dwStartTick < ptFound->ptInst->dwStartTick))
			ptFound = &sgatSoundChannels[i];
	}
	return ptFound;
}

BOOL __fastcall SoundChanIsBufferPlaying(SOUNDCHANNEL *ptChannel)
{
	if (!ptChannel || !ptChannel->ptSample)
		return FALSE;
	return ((BOOL (__fastcall *)(struct D2SAMPLE *))D2SoundSmpIsBufferPlayingRaw)(ptChannel->ptSample);
}
