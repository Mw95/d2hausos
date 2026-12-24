#ifndef MATCHC_D2SOUND_IMPORTS_WRAPPERS_H
#define MATCHC_D2SOUND_IMPORTS_WRAPPERS_H

#include "D2sound.imports.h"

#ifndef D2SoundInit
#define D2SoundInit() \
	D2SoundInit()
#endif

#ifndef D2SoundGetDirectSound
#define D2SoundGetDirectSound() \
	((void *)D2soundOrdinal10002())
#endif

#ifndef D2SoundSmpStop
#define D2SoundSmpStop(ptSample) \
	((void(__fastcall *)(void *))D2soundOrdinal10012)((void *)(ptSample))
#endif

#ifndef D2SoundSmpGetStreamPosition
#define D2SoundSmpGetStreamPosition(ptSample) \
	((DWORD(__fastcall *)(void *))D2soundOrdinal10018)((void *)(ptSample))
#endif

#ifndef D2SoundSmpSetMasterVolume
#define D2SoundSmpSetMasterVolume(nVolume) \
	D2soundOrdinal10027((DWORD)(nVolume))
#endif

#ifndef D2SoundSmpFadeOutMaster
#define D2SoundSmpFadeOutMaster(nDuration) \
	((void(__fastcall *)(DWORD))D2soundOrdinal10029)((DWORD)(nDuration))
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

#ifndef D2SoundUtilListFree
#define D2SoundUtilListFree(pptHead) \
	((D2THISCALL *)(pptHead))->D2soundOrdinal10062()
#endif

#ifndef D2SoundUtilListAppend
#define D2SoundUtilListAppend(pptHead, pItem) \
	((void *)D2soundOrdinal10063((DWORD)(pptHead), (DWORD)(pItem)))
#endif

#ifndef D2SoundGetDirectSoundRaw
#define D2SoundGetDirectSoundRaw D2soundOrdinal10002
#endif
#ifndef D2SoundSmpStopRaw
#define D2SoundSmpStopRaw D2soundOrdinal10012
#endif
#ifndef D2SoundSmpSetPositionRaw
#define D2SoundSmpSetPositionRaw D2soundOrdinal10017_ThisCall
#endif
#ifndef D2SoundSmpGetStreamPositionRaw
#define D2SoundSmpGetStreamPositionRaw D2soundOrdinal10018
#endif
#ifndef D2SoundSmpSetMasterVolumeRaw
#define D2SoundSmpSetMasterVolumeRaw D2soundOrdinal10027
#endif
#ifndef D2SoundSmpFadeOutMasterRaw
#define D2SoundSmpFadeOutMasterRaw D2soundOrdinal10029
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
#ifndef D2SoundUtilListAppendRaw
#define D2SoundUtilListAppendRaw D2soundOrdinal10063
#endif
#endif
