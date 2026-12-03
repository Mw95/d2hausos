#ifndef MATCHC_D2SOUND_IMPORTS_WRAPPERS_H
#define MATCHC_D2SOUND_IMPORTS_WRAPPERS_H

#include "D2sound.imports.h"

#ifndef D2SoundInit
#define D2SoundInit() \
	D2soundOrdinal10000()
#endif

#ifndef D2SoundShutdown
#define D2SoundShutdown() \
	D2soundOrdinal10001()
#endif

#ifndef D2SoundGetDirectSound
#define D2SoundGetDirectSound() \
	((void *)D2soundOrdinal10002())
#endif

#ifndef D2SoundIs3D
#define D2SoundIs3D() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10003)())
#endif

#ifndef D2SoundIsEaxWanted
#define D2SoundIsEaxWanted() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10004)())
#endif

#ifndef D2SoundReturnFalse
#define D2SoundReturnFalse() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10005)())
#endif

#ifndef D2SoundSetEnvironment
#define D2SoundSetEnvironment(ptEnvironment) \
	((void(__fastcall *)(void *))D2soundOrdinal10006)((void *)(ptEnvironment))
#endif

#ifndef D2SoundSmpCreate
#define D2SoundSmpCreate(dwFlags) \
	((void *)((void *(__fastcall *)(DWORD))D2soundOrdinal10007)((DWORD)(dwFlags)))
#endif

#ifndef D2SoundSmpFree
#define D2SoundSmpFree(ptSample) \
	((void(__fastcall *)(void *))D2soundOrdinal10008)((void *)(ptSample))
#endif

#ifndef D2SoundSmpReset
#define D2SoundSmpReset(ptSample) \
	((void(__fastcall *)(void *))D2soundOrdinal10009)((void *)(ptSample))
#endif

#ifndef D2SoundSmpSetWave
#define D2SoundSmpSetWave(ptSample, pbWaveData, dwWaveSize)                                      \
	((BOOL)((DWORD(__fastcall *)(void *, void *, DWORD))D2soundOrdinal10010)((void *)(ptSample), \
		(void *)(pbWaveData), (DWORD)(dwWaveSize)))
#endif

#ifndef D2SoundSmpPlay
#define D2SoundSmpPlay(ptSample) \
	((BOOL)((DWORD(__fastcall *)(void *))D2soundOrdinal10011)((void *)(ptSample)))
#endif

#ifndef D2SoundSmpStop
#define D2SoundSmpStop(ptSample) \
	((void(__fastcall *)(void *))D2soundOrdinal10012)((void *)(ptSample))
#endif

#ifndef D2SoundSmpIsPlaying
#define D2SoundSmpIsPlaying(ptSample) \
	((BOOL)((DWORD(__fastcall *)(void *))D2soundOrdinal10013)((void *)(ptSample)))
#endif

#ifndef D2SoundSmpSetVolume
#define D2SoundSmpSetVolume(ptSample, nVolume)                                              \
	((HRESULT)((DWORD(__fastcall *)(void *, DWORD))D2soundOrdinal10014)((void *)(ptSample), \
		(DWORD)(nVolume)))
#endif

#ifndef D2SoundSmpGetVolume
#define D2SoundSmpGetVolume(ptSample) \
	((int)D2soundOrdinal10015((DWORD)(ptSample)))
#endif

#ifndef D2SoundSmpSetPan
#define D2SoundSmpSetPan(ptSample, nPan) \
	((HRESULT)((DWORD(__fastcall *)(void *, DWORD))D2soundOrdinal10016)((void *)(ptSample), (DWORD)(nPan)))
#endif

#ifndef D2SoundSmpGetStreamPosition
#define D2SoundSmpGetStreamPosition(ptSample) \
	((DWORD(__fastcall *)(void *))D2soundOrdinal10018)((void *)(ptSample))
#endif

#ifndef D2SoundSmpSetLoop
#define D2SoundSmpSetLoop(ptSample, fLoop) \
	((void(__fastcall *)(void *, DWORD))D2soundOrdinal10019)((void *)(ptSample), (DWORD)(fLoop))
#endif

#ifndef D2SoundSmpSetLoopBlockStart
#define D2SoundSmpSetLoopBlockStart(ptSample, dwLoopBlockStart)                  \
	((void(__fastcall *)(void *, DWORD))D2soundOrdinal10020)((void *)(ptSample), \
		(DWORD)(dwLoopBlockStart))
#endif

#ifndef D2SoundSmpIsStream
#define D2SoundSmpIsStream(ptSample) \
	((BOOL)((DWORD(__fastcall *)(void *))D2soundOrdinal10023)((void *)(ptSample)))
#endif

#ifndef D2SoundSmpFade
#define D2SoundSmpFade(ptSample, nVolume, nDuration) \
	D2soundOrdinal10024((DWORD)(ptSample), (DWORD)(nVolume), (DWORD)(nDuration))
#endif

#ifndef D2SoundSmpPlayStream
#define D2SoundSmpPlayStream(ptSample, pszFile, dwPosition, fFlag40000)                                 \
	((BOOL)((DWORD(__fastcall *)(void *, void *, DWORD, DWORD))D2soundOrdinal10025)((void *)(ptSample), \
		(void *)(pszFile), (DWORD)(dwPosition), (DWORD)(fFlag40000)))
#endif

#ifndef D2SoundSmpStopStream
#define D2SoundSmpStopStream(ptSample) \
	D2soundOrdinal10026((DWORD)(ptSample))
#endif

#ifndef D2SoundSmpSetMasterVolume
#define D2SoundSmpSetMasterVolume(nVolume) \
	D2soundOrdinal10027((DWORD)(nVolume))
#endif

#ifndef D2SoundSmpGetMasterVolume
#define D2SoundSmpGetMasterVolume() \
	((int)((DWORD(__fastcall *)(void))D2soundOrdinal10028)())
#endif

#ifndef D2SoundSmpFadeOutMaster
#define D2SoundSmpFadeOutMaster(nDuration) \
	((void(__fastcall *)(DWORD))D2soundOrdinal10029)((DWORD)(nDuration))
#endif

#ifndef D2SoundSmpMusicPlay
#define D2SoundSmpMusicPlay(pszFile, fFlag40000) \
	((BOOL)D2soundOrdinal10030((DWORD)(pszFile), (DWORD)(fFlag40000)))
#endif

#ifndef D2SoundSmpMusicStop
#define D2SoundSmpMusicStop() \
	((void(__fastcall *)(void))D2soundOrdinal10031)()
#endif

#ifndef D2SoundSmpMusicIsPlaying
#define D2SoundSmpMusicIsPlaying() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10032)())
#endif

#ifndef D2SoundSmpMusicNext
#define D2SoundSmpMusicNext() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10033)())
#endif

#ifndef D2SoundSmpMusicSetState
#define D2SoundSmpMusicSetState(dwState) \
	D2soundOrdinal10034((DWORD)(dwState))
#endif

#ifndef D2SoundSmpGetState
#define D2SoundSmpGetState() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10035)()
#endif

#ifndef D2SoundFastInit
#define D2SoundFastInit() \
	((void(__fastcall *)(void))D2soundOrdinal10036)()
#endif

#ifndef D2SoundFastShutdown
#define D2SoundFastShutdown() \
	((void(__fastcall *)(void))D2soundOrdinal10037)()
#endif

#ifndef D2SoundFastLoad
#define D2SoundFastLoad(pszFile) \
	D2soundOrdinal10038((DWORD)(pszFile))
#endif

#ifndef D2SoundFastPlay
#define D2SoundFastPlay(pszFile) \
	D2soundOrdinal10039((DWORD)(pszFile))
#endif

#ifndef D2SoundFastIsPlaying
#define D2SoundFastIsPlaying() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10040)())
#endif

#ifndef D2SoundFastStopAll
#define D2SoundFastStopAll() \
	((void(__fastcall *)(void))D2soundOrdinal10041)()
#endif

#ifndef D2SoundFastFadeAll
#define D2SoundFastFadeAll() \
	((void(__fastcall *)(void))D2soundOrdinal10042)()
#endif

#ifndef D2SoundLoadConfig
#define D2SoundLoadConfig() \
	((void(__fastcall *)(void))D2soundOrdinal10043)()
#endif

#ifndef D2SoundGetSoundMixer
#define D2SoundGetSoundMixer() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10044)()
#endif

#ifndef D2SoundSetSoundMixer
#define D2SoundSetSoundMixer(dwValue) \
	D2soundOrdinal10045((DWORD)(dwValue))
#endif

#ifndef D2SoundGetMasterVolume
#define D2SoundGetMasterVolume() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10046)()
#endif

#ifndef D2SoundSetMasterVolume
#define D2SoundSetMasterVolume(dwValue) \
	D2soundOrdinal10047((DWORD)(dwValue))
#endif

#ifndef D2SoundGetMusicVolume
#define D2SoundGetMusicVolume() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10048)()
#endif

#ifndef D2SoundSetMusicVolume
#define D2SoundSetMusicVolume(dwValue) \
	D2soundOrdinal10049((DWORD)(dwValue))
#endif

#ifndef D2SoundGetPositionalBias
#define D2SoundGetPositionalBias() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10050)()
#endif

#ifndef D2SoundSetPositionalBias
#define D2SoundSetPositionalBias(dwValue) \
	D2soundOrdinal10051((DWORD)(dwValue))
#endif

#ifndef D2SoundGetNpcSpeech
#define D2SoundGetNpcSpeech() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10052)()
#endif

#ifndef D2SoundSetNpcSpeech
#define D2SoundSetNpcSpeech(dwValue) \
	D2soundOrdinal10053((DWORD)(dwValue))
#endif

#ifndef D2SoundUtilParseWave
#define D2SoundUtilParseWave(pbWaveData, pdwWaveSize, ptFormat)                                        \
	((void *)((void *(__fastcall *)(void *, void *, void *))D2soundOrdinal10056)((void *)(pbWaveData), \
		(void *)(pdwWaveSize), (void *)(ptFormat)))
#endif

#ifndef D2SoundUtilListPush
#define D2SoundUtilListPush(pptHead, pItem) \
	((void *)D2soundOrdinal10058((DWORD)(pptHead), (DWORD)(pItem)))
#endif

#ifndef D2SoundUtilListRemove
#define D2SoundUtilListRemove(pptHead, pItem) \
	D2soundOrdinal10059((DWORD)(pptHead), (DWORD)(pItem))
#endif

#ifndef D2SoundUtilListContains
#define D2SoundUtilListContains(ptHead, pItem) \
	((BOOL)D2soundOrdinal10060((DWORD)(ptHead), (DWORD)(pItem)))
#endif

#ifndef D2SoundUtilListCount
#define D2SoundUtilListCount(ptHead) \
	((int)D2soundOrdinal10061((DWORD)(ptHead)))
#endif

#ifndef D2SoundUtilListFree
#define D2SoundUtilListFree(pptHead) \
	((D2THISCALL *)(pptHead))->D2soundOrdinal10062()
#endif

#ifndef D2SoundUtilListAppend
#define D2SoundUtilListAppend(pptHead, pItem) \
	((void *)D2soundOrdinal10063((DWORD)(pptHead), (DWORD)(pItem)))
#endif

#ifndef D2SoundSmpIsBufferPlaying
#define D2SoundSmpIsBufferPlaying(ptSample) \
	((BOOL)((DWORD(__fastcall *)(void *))D2soundOrdinal10064)((void *)(ptSample)))
#endif

#ifndef D2SoundSmpMusicFade
#define D2SoundSmpMusicFade() \
	((void(__fastcall *)(void))D2soundOrdinal10065)()
#endif

#ifndef D2SoundFastIsActive
#define D2SoundFastIsActive() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10066)())
#endif

#ifndef D2SoundSmpNothingFirst
#define D2SoundSmpNothingFirst() \
	((void(__fastcall *)(void))D2soundOrdinal10067)()
#endif

#ifndef D2SoundSmpNothingSecond
#define D2SoundSmpNothingSecond() \
	((void(__fastcall *)(void))D2soundOrdinal10068)()
#endif

#ifndef D2SoundGetOptionsMusic
#define D2SoundGetOptionsMusic() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10069)()
#endif

#ifndef D2SoundSetOptionsMusic
#define D2SoundSetOptionsMusic(dwValue) \
	D2soundOrdinal10070((DWORD)(dwValue))
#endif

#ifndef D2SoundInitRaw
#define D2SoundInitRaw D2soundOrdinal10000
#endif
#ifndef D2SoundShutdownRaw
#define D2SoundShutdownRaw D2soundOrdinal10001
#endif
#ifndef D2SoundGetDirectSoundRaw
#define D2SoundGetDirectSoundRaw D2soundOrdinal10002
#endif
#ifndef D2SoundIs3DRaw
#define D2SoundIs3DRaw D2soundOrdinal10003
#endif
#ifndef D2SoundIsEaxWantedRaw
#define D2SoundIsEaxWantedRaw D2soundOrdinal10004
#endif
#ifndef D2SoundReturnFalseRaw
#define D2SoundReturnFalseRaw D2soundOrdinal10005
#endif
#ifndef D2SoundSetEnvironmentRaw
#define D2SoundSetEnvironmentRaw D2soundOrdinal10006
#endif
#ifndef D2SoundSmpCreateRaw
#define D2SoundSmpCreateRaw D2soundOrdinal10007
#endif
#ifndef D2SoundSmpFreeRaw
#define D2SoundSmpFreeRaw D2soundOrdinal10008
#endif
#ifndef D2SoundSmpResetRaw
#define D2SoundSmpResetRaw D2soundOrdinal10009
#endif
#ifndef D2SoundSmpSetWaveRaw
#define D2SoundSmpSetWaveRaw D2soundOrdinal10010
#endif
#ifndef D2SoundSmpPlayRaw
#define D2SoundSmpPlayRaw D2soundOrdinal10011
#endif
#ifndef D2SoundSmpStopRaw
#define D2SoundSmpStopRaw D2soundOrdinal10012
#endif
#ifndef D2SoundSmpIsPlayingRaw
#define D2SoundSmpIsPlayingRaw D2soundOrdinal10013
#endif
#ifndef D2SoundSmpSetVolumeRaw
#define D2SoundSmpSetVolumeRaw D2soundOrdinal10014
#endif
#ifndef D2SoundSmpGetVolumeRaw
#define D2SoundSmpGetVolumeRaw D2soundOrdinal10015
#endif
#ifndef D2SoundSmpSetPanRaw
#define D2SoundSmpSetPanRaw D2soundOrdinal10016
#endif
#ifndef D2SoundSmpSetPositionRaw
#define D2SoundSmpSetPositionRaw D2soundOrdinal10017_ThisCall
#endif
#ifndef D2SoundSmpGetStreamPositionRaw
#define D2SoundSmpGetStreamPositionRaw D2soundOrdinal10018
#endif
#ifndef D2SoundSmpSetLoopRaw
#define D2SoundSmpSetLoopRaw D2soundOrdinal10019
#endif
#ifndef D2SoundSmpSetLoopBlockStartRaw
#define D2SoundSmpSetLoopBlockStartRaw D2soundOrdinal10020
#endif
#ifndef D2SoundSmpSetReverbMixRaw
#endif
#ifndef D2SoundSmpSetReverbLevelRaw
#endif
#ifndef D2SoundSmpIsStreamRaw
#define D2SoundSmpIsStreamRaw D2soundOrdinal10023
#endif
#ifndef D2SoundSmpFadeRaw
#define D2SoundSmpFadeRaw D2soundOrdinal10024
#endif
#ifndef D2SoundSmpPlayStreamRaw
#define D2SoundSmpPlayStreamRaw D2soundOrdinal10025
#endif
#ifndef D2SoundSmpStopStreamRaw
#define D2SoundSmpStopStreamRaw D2soundOrdinal10026
#endif
#ifndef D2SoundSmpSetMasterVolumeRaw
#define D2SoundSmpSetMasterVolumeRaw D2soundOrdinal10027
#endif
#ifndef D2SoundSmpGetMasterVolumeRaw
#define D2SoundSmpGetMasterVolumeRaw D2soundOrdinal10028
#endif
#ifndef D2SoundSmpFadeOutMasterRaw
#define D2SoundSmpFadeOutMasterRaw D2soundOrdinal10029
#endif
#ifndef D2SoundSmpMusicPlayRaw
#define D2SoundSmpMusicPlayRaw D2soundOrdinal10030
#endif
#ifndef D2SoundSmpMusicStopRaw
#define D2SoundSmpMusicStopRaw D2soundOrdinal10031
#endif
#ifndef D2SoundSmpMusicIsPlayingRaw
#define D2SoundSmpMusicIsPlayingRaw D2soundOrdinal10032
#endif
#ifndef D2SoundSmpMusicNextRaw
#define D2SoundSmpMusicNextRaw D2soundOrdinal10033
#endif
#ifndef D2SoundSmpMusicSetStateRaw
#define D2SoundSmpMusicSetStateRaw D2soundOrdinal10034
#endif
#ifndef D2SoundSmpGetStateRaw
#define D2SoundSmpGetStateRaw D2soundOrdinal10035
#endif
#ifndef D2SoundFastInitRaw
#define D2SoundFastInitRaw D2soundOrdinal10036
#endif
#ifndef D2SoundFastShutdownRaw
#define D2SoundFastShutdownRaw D2soundOrdinal10037
#endif
#ifndef D2SoundFastLoadRaw
#define D2SoundFastLoadRaw D2soundOrdinal10038
#endif
#ifndef D2SoundFastPlayRaw
#define D2SoundFastPlayRaw D2soundOrdinal10039
#endif
#ifndef D2SoundFastIsPlayingRaw
#define D2SoundFastIsPlayingRaw D2soundOrdinal10040
#endif
#ifndef D2SoundFastStopAllRaw
#define D2SoundFastStopAllRaw D2soundOrdinal10041
#endif
#ifndef D2SoundFastFadeAllRaw
#define D2SoundFastFadeAllRaw D2soundOrdinal10042
#endif
#ifndef D2SoundLoadConfigRaw
#define D2SoundLoadConfigRaw D2soundOrdinal10043
#endif
#ifndef D2SoundGetSoundMixerRaw
#define D2SoundGetSoundMixerRaw D2soundOrdinal10044
#endif
#ifndef D2SoundSetSoundMixerRaw
#define D2SoundSetSoundMixerRaw D2soundOrdinal10045
#endif
#ifndef D2SoundGetMasterVolumeRaw
#define D2SoundGetMasterVolumeRaw D2soundOrdinal10046
#endif
#ifndef D2SoundSetMasterVolumeRaw
#define D2SoundSetMasterVolumeRaw D2soundOrdinal10047
#endif
#ifndef D2SoundGetMusicVolumeRaw
#define D2SoundGetMusicVolumeRaw D2soundOrdinal10048
#endif
#ifndef D2SoundSetMusicVolumeRaw
#define D2SoundSetMusicVolumeRaw D2soundOrdinal10049
#endif
#ifndef D2SoundGetPositionalBiasRaw
#define D2SoundGetPositionalBiasRaw D2soundOrdinal10050
#endif
#ifndef D2SoundSetPositionalBiasRaw
#define D2SoundSetPositionalBiasRaw D2soundOrdinal10051
#endif
#ifndef D2SoundGetNpcSpeechRaw
#define D2SoundGetNpcSpeechRaw D2soundOrdinal10052
#endif
#ifndef D2SoundSetNpcSpeechRaw
#define D2SoundSetNpcSpeechRaw D2soundOrdinal10053
#endif
#ifndef D2SoundUtilRatioToDecibelsRaw
#define D2SoundUtilRatioToDecibelsRaw D2soundOrdinal10054
#endif
#ifndef D2SoundUtilMillibelsToGainRaw
#define D2SoundUtilMillibelsToGainRaw D2soundOrdinal10055
#endif
#ifndef D2SoundUtilParseWaveRaw
#define D2SoundUtilParseWaveRaw D2soundOrdinal10056
#endif
#ifndef D2SoundUtilCalcVolumePanRaw
#define D2SoundUtilCalcVolumePanRaw D2soundOrdinal10057
#endif
#ifndef D2SoundUtilListPushRaw
#define D2SoundUtilListPushRaw D2soundOrdinal10058
#endif
#ifndef D2SoundUtilListRemoveRaw
#define D2SoundUtilListRemoveRaw D2soundOrdinal10059
#endif
#ifndef D2SoundUtilListContainsRaw
#define D2SoundUtilListContainsRaw D2soundOrdinal10060
#endif
#ifndef D2SoundUtilListCountRaw
#define D2SoundUtilListCountRaw D2soundOrdinal10061
#endif
#ifndef D2SoundUtilListFreeRaw
#endif
#ifndef D2SoundUtilListAppendRaw
#define D2SoundUtilListAppendRaw D2soundOrdinal10063
#endif
#ifndef D2SoundSmpIsBufferPlayingRaw
#define D2SoundSmpIsBufferPlayingRaw D2soundOrdinal10064
#endif
#ifndef D2SoundSmpMusicFadeRaw
#define D2SoundSmpMusicFadeRaw D2soundOrdinal10065
#endif
#ifndef D2SoundFastIsActiveRaw
#define D2SoundFastIsActiveRaw D2soundOrdinal10066
#endif
#ifndef D2SoundSmpNothingFirstRaw
#define D2SoundSmpNothingFirstRaw D2soundOrdinal10067
#endif
#ifndef D2SoundSmpNothingSecondRaw
#define D2SoundSmpNothingSecondRaw D2soundOrdinal10068
#endif
#ifndef D2SoundGetOptionsMusicRaw
#define D2SoundGetOptionsMusicRaw D2soundOrdinal10069
#endif
#ifndef D2SoundSetOptionsMusicRaw
#define D2SoundSetOptionsMusicRaw D2soundOrdinal10070
#endif

#endif
