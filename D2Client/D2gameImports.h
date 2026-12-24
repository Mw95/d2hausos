#ifndef MATCHC_D2GAME_IMPORTS_WRAPPERS_H
#define MATCHC_D2GAME_IMPORTS_WRAPPERS_H

#include "D2game.imports.h"

#ifndef D2gameGameSetDataTable
#define D2gameGameSetDataTable(ptGameDataTbl, phGameList) \
	D2gameOrdinal10002((DWORD)(ptGameDataTbl), (DWORD)(phGameList))
#endif

#ifndef D2gameGameReceiveData
#define D2gameGameReceiveData(dwClientId, pbData, wLength, wTotal, bDrop)                       \
	GameReceiveData((DWORD)(dwClientId), (pbData), (DWORD)(wLength), (DWORD)(wTotal), \
		(DWORD)(bDrop))
#endif

#ifndef D2gameGameGetFps
#define D2gameGameGetFps() \
	D2gameOrdinal10051()
#endif

#ifndef D2gameGameSetDataTableRaw
#define D2gameGameSetDataTableRaw D2gameOrdinal10002
#endif
#ifndef D2gameTaskQueueGameRaw
#define D2gameTaskQueueGameRaw D2gameOrdinal10042
#endif
#ifndef D2gameGameCreateRaw
#define D2gameGameCreateRaw D2gameOrdinal10047
#endif
#ifndef D2gameGameGetFpsRaw
#define D2gameGameGetFpsRaw D2gameOrdinal10051
#endif

#endif
