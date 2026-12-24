#ifndef MATCHC_D2SOUND_IMPORTS_H
#define MATCHC_D2SOUND_IMPORTS_H

#include <windows.h>

struct D2SOUNDENVIRONMENT;
struct D2SAMPLE;
struct D2SOUNDLISTNODE;

void __fastcall D2SoundInit(BOOL);
void __fastcall D2SoundShutdown(void);
BOOL __fastcall D2SoundIs3D(void);
BOOL __fastcall D2SoundIsEaxWanted(void);
BOOL __fastcall D2SoundReturnFalse(void);
void __fastcall D2SoundSetEnvironment(D2SOUNDENVIRONMENT *);
D2SAMPLE *__fastcall D2SoundSmpCreate(DWORD);
void __fastcall D2SoundSmpFree(D2SAMPLE *);
void __fastcall D2SoundSmpReset(D2SAMPLE *);
BOOL __fastcall D2SoundSmpSetWave(D2SAMPLE *, void *, DWORD);
BOOL __fastcall D2SoundSmpPlay(D2SAMPLE *);
BOOL __fastcall D2SoundSmpIsPlaying(D2SAMPLE *);
HRESULT __fastcall D2SoundSmpSetVolume(D2SAMPLE *, int);
int __fastcall D2SoundSmpGetVolume(D2SAMPLE *);
HRESULT __fastcall D2SoundSmpSetPan(D2SAMPLE *, int);
void __fastcall D2SoundSmpSetLoop(D2SAMPLE *, BOOL);
void __fastcall D2SoundSmpSetLoopBlockStart(D2SAMPLE *, DWORD);
BOOL __fastcall D2SoundSmpIsStream(D2SAMPLE *);
void __fastcall D2SoundSmpFade(D2SAMPLE *, int, int);
BOOL __fastcall D2SoundSmpPlayStream(D2SAMPLE *, const char *, DWORD, BOOL);
void __fastcall D2SoundSmpStopStream(D2SAMPLE *);
int __fastcall D2SoundSmpGetMasterVolume(void);
BOOL __fastcall D2SoundSmpMusicPlay(const char *, BOOL);
void __fastcall D2SoundSmpMusicStop(void);
BOOL __fastcall D2SoundSmpMusicIsPlaying(void);
BOOL __fastcall D2SoundSmpMusicNext(void);
void __fastcall D2SoundSmpMusicSetState(DWORD);
DWORD __fastcall D2SoundSmpGetState(void);
void __fastcall D2SoundFastInit(void);
void __fastcall D2SoundFastShutdown(void);
void __fastcall D2SoundFastLoad(const char *);
void __fastcall D2SoundFastPlay(const char *);
BOOL __fastcall D2SoundFastIsPlaying(void);
void __fastcall D2SoundFastStopAll(void);
void __fastcall D2SoundFastFadeAll(void);
void __fastcall D2SoundLoadConfig(void);
DWORD __fastcall D2SoundGetSoundMixer(void);
DWORD __fastcall D2SoundSetSoundMixer(DWORD);
DWORD __fastcall D2SoundGetMasterVolume(void);
DWORD __fastcall D2SoundSetMasterVolume(DWORD);
DWORD __fastcall D2SoundGetMusicVolume(void);
DWORD __fastcall D2SoundSetMusicVolume(DWORD);
DWORD __fastcall D2SoundGetPositionalBias(void);
DWORD __fastcall D2SoundSetPositionalBias(DWORD);
DWORD __fastcall D2SoundGetNpcSpeech(void);
DWORD __fastcall D2SoundSetNpcSpeech(DWORD);
float __stdcall D2SoundUtilRatioToDecibels(float, float, float);
float __stdcall D2SoundUtilMillibelsToGain(float);
void *__fastcall D2SoundUtilParseWave(void *, DWORD *, WAVEFORMATEX *);
void __fastcall D2SoundUtilCalcVolumePan(int *, int *, float, float, float);
int __fastcall D2SoundUtilListCount(D2SOUNDLISTNODE *);
BOOL __fastcall D2SoundSmpIsBufferPlaying(D2SAMPLE *);
void __fastcall D2SoundSmpMusicFade(void);
BOOL __fastcall D2SoundFastIsActive(void);
void __fastcall D2SoundSmpNothingFirst(void);
void __fastcall D2SoundSmpNothingSecond(void);
DWORD __fastcall D2SoundGetOptionsMusic(void);
DWORD __fastcall D2SoundSetOptionsMusic(DWORD);

extern "C"
{
	DWORD __fastcall D2soundOrdinal10002(void);
	DWORD __fastcall D2soundOrdinal10012(DWORD, DWORD);
	DWORD __fastcall D2soundOrdinal10018(DWORD);
	void __fastcall D2soundOrdinal10027(DWORD);
	DWORD __fastcall D2soundOrdinal10029(DWORD, DWORD);
	DWORD __fastcall D2soundOrdinal10058(DWORD, DWORD);
	void __fastcall D2soundOrdinal10059(DWORD, DWORD);
	DWORD __fastcall D2soundOrdinal10060(DWORD, DWORD);
	DWORD __fastcall D2soundOrdinal10063(DWORD, DWORD);
}

#endif
