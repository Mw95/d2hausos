#ifndef MATCHC_D2GAME_IMPORTS_WRAPPERS_H
#define MATCHC_D2GAME_IMPORTS_WRAPPERS_H

#include "D2game.imports.h"

#ifndef D2gameArenaGetUnwrittenValue
#define D2gameArenaGetUnwrittenValue() \
	D2gameOrdinal10001()
#endif

#ifndef D2gameGameSetDataTable
#define D2gameGameSetDataTable(ptGameDataTbl, phGameList) \
	D2gameOrdinal10002((DWORD)(ptGameDataTbl), (DWORD)(phGameList))
#endif

#ifndef D2gameGameProcessMessages
#define D2gameGameProcessMessages() \
	D2gameOrdinal10003()
#endif

#ifndef D2gameGameUpdateAll
#define D2gameGameUpdateAll(bLimit) \
	D2gameOrdinal10004((DWORD)(bLimit))
#endif

#ifndef D2gameGameSendAll
#define D2gameGameSendAll(fUpdated, fFinal) \
	D2gameOrdinal10005((DWORD)(fUpdated), (DWORD)(fFinal))
#endif

#ifndef D2gameGameCloseAll
#define D2gameGameCloseAll() \
	D2gameOrdinal10006()
#endif

#ifndef D2gameGameReceiveData
#define D2gameGameReceiveData(dwClientId, pbData, wLength, wTotal, bDrop)                       \
	D2gameOrdinal10007((DWORD)(dwClientId), (DWORD)(pbData), (DWORD)(wLength), (DWORD)(wTotal), \
		(DWORD)(bDrop))
#endif

#ifndef D2gameGameSetFps
#define D2gameGameSetFps(nFps) \
	((int)D2gameOrdinal10008((DWORD)(nFps)))
#endif

#ifndef D2gameGameSetStartAct
#define D2gameGameSetStartAct(dwAct) \
	D2gameOrdinal10009((DWORD)(dwAct))
#endif

#ifndef D2gameGameSetSeed
#define D2gameGameSetSeed(dwSeed) \
	D2gameOrdinal10010((DWORD)(dwSeed))
#endif

#ifndef D2gameGameGetFirstSeed
#define D2gameGameGetFirstSeed() \
	D2gameOrdinal10011()
#endif

#ifndef D2gameGameGetCount
#define D2gameGameGetCount() \
	((int)D2gameOrdinal10012())
#endif

#ifndef D2gameGameGetNumClients
#define D2gameGameGetNumClients(wGameId) \
	((int)((DWORD(__stdcall *)(WORD))D2gameOrdinal10013)((WORD)(wGameId)))
#endif

#ifndef D2gameGameGetInfo
#define D2gameGameGetInfo(wGameId, ptInfo) \
	((BOOL)D2gameOrdinal10014((DWORD)(wGameId), (DWORD)(ptInfo)))
#endif

#ifndef D2gameGameGetIds
#define D2gameGameGetIds(pwIds, nMax) \
	((int)D2gameOrdinal10015((DWORD)(pwIds), (DWORD)(nMax)))
#endif

#ifndef D2gameGameCountPlayers
#define D2gameGameCountPlayers(wGameId) \
	((int)((DWORD(__stdcall *)(WORD))D2gameOrdinal10016)((WORD)(wGameId)))
#endif

#ifndef D2gameGameGetPlayerInfo
#define D2gameGameGetPlayerInfo(wGameId, ptInfo, nMax)                                                     \
	((int)((DWORD(__stdcall *)(WORD, void *, DWORD))D2gameOrdinal10017)((WORD)(wGameId), (void *)(ptInfo), \
		(DWORD)(nMax)))
#endif

#ifndef D2gameGameGetUnitInfo
#define D2gameGameGetUnitInfo(wGameId, nCount, ptInfo, peTOUs, pdwIds)                                   \
	((int)((DWORD(__stdcall *)(WORD, DWORD, void *, void *, void *))D2gameOrdinal10018)((WORD)(wGameId), \
		(DWORD)(nCount), (void *)(ptInfo), (void *)(peTOUs), (void *)(pdwIds)))
#endif

#ifndef D2gameGameCountUnitClasses
#define D2gameGameCountUnitClasses(wGameId, ptList, eType) \
	D2gameOrdinal10019((DWORD)(wGameId), (DWORD)(ptList), (DWORD)(eType))
#endif

#ifndef D2gameGameCountAllUnits
#define D2gameGameCountAllUnits(ptCensus) \
	D2gameOrdinal10020((DWORD)(ptCensus))
#endif

#ifndef D2gameGameBroadcast
#define D2gameGameBroadcast(bEvent, dwArg, szText) \
	D2gameOrdinal10021((DWORD)(bEvent), (DWORD)(dwArg), (DWORD)(szText))
#endif

#ifndef D2gameGameSendText
#define D2gameGameSendText(wGameId, szText) \
	((void(__stdcall *)(WORD, void *))D2gameOrdinal10022)((WORD)(wGameId), (void *)(szText))
#endif

#ifndef D2gameGameSetEventCallbacks
#define D2gameGameSetEventCallbacks(ptTable) \
	D2gameOrdinal10023((DWORD)(ptTable))
#endif

#ifndef D2gameGameKickClient
#define D2gameGameKickClient(dwClientId) \
	D2gameOrdinal10024((DWORD)(dwClientId))
#endif

#ifndef D2gameDebugFindUnit
#define D2gameDebugFindUnit(eType, dwId) \
	((void *)D2gameOrdinal10025((DWORD)(eType), (DWORD)(dwId)))
#endif

#ifndef D2gameDebugGetAct
#define D2gameDebugGetAct(nAct) \
	((void *)D2gameOrdinal10026((DWORD)(nAct)))
#endif

#ifndef D2gameDebugCountMonsters
#define D2gameDebugCountMonsters() \
	((int)D2gameOrdinal10027())
#endif

#ifndef D2gameDebugFindRoom
#define D2gameDebugFindRoom(bAct, nX, nY) \
	((void *)D2gameOrdinal10028((DWORD)(bAct), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef D2gamePlrSaveCharacterStd
#define D2gamePlrSaveCharacterStd(ptGame, hUnit, pszName) \
	D2gameOrdinal10029((DWORD)(ptGame), (DWORD)(hUnit), (DWORD)(pszName))
#endif

#ifndef D2gameSUnitDmgRollRange
#define D2gameSUnitDmgRollRange(hUnit, pnFirst, pnSecond) \
	((BOOL)D2gameOrdinal10033((DWORD)(hUnit), (DWORD)(pnFirst), (DWORD)(pnSecond)))
#endif

#ifndef D2gameQuestsClearGate
#define D2gameQuestsClearGate() \
	D2gameOrdinal10035()
#endif

#ifndef D2gamePlrMsgSetSaveEnabled
#define D2gamePlrMsgSetSaveEnabled(dwEnabled) \
	D2gameOrdinal10036((DWORD)(dwEnabled))
#define D2gamePlayerSetPlayersOverride(nPlayers) \
	D2gameOrdinal10059((DWORD)(nPlayers))
#endif

#ifndef D2gameQuestsGetPickedSet
#define D2gameQuestsGetPickedSet(ptGame) \
	D2gameOrdinal10037((DWORD)(ptGame))
#endif

#ifndef D2gameQuestsTestQuest
#define D2gameQuestsTestQuest(ptGame, nQuest) \
	((BOOL)D2gameOrdinal10038((DWORD)(ptGame), (DWORD)(nQuest)))
#endif

#ifndef D2gameTaskInitTimer
#define D2gameTaskInitTimer() \
	D2gameOrdinal10039()
#endif

#ifndef D2gameTaskFreeQueues
#define D2gameTaskFreeQueues() \
	D2gameOrdinal10040()
#endif

#ifndef D2gameTaskCreateQueue
#define D2gameTaskCreateQueue() \
	((int)((DWORD(__cdecl *)(void))D2gameOrdinal10041)())
#endif

#ifndef D2gameTaskGetDue
#define D2gameTaskGetDue(nQueue, pptTask) \
	((int)D2gameOrdinal10043((DWORD)(nQueue), (DWORD)(pptTask)))
#endif

#ifndef D2gameTaskGetWait
#define D2gameTaskGetWait(nQueue) \
	((int)D2gameOrdinal10044((DWORD)(nQueue)))
#endif

#ifndef D2gameTaskProcessGame
#define D2gameTaskProcessGame(nQueue, ptTask) \
	D2gameOrdinal10045((DWORD)(nQueue), (DWORD)(ptTask))
#endif

#ifndef D2gameGameServerInit
#define D2gameGameServerInit() \
	((BOOL)D2gameOrdinal10046())
#endif

#ifndef D2gameGuildsReceiveSave
#define D2gameGuildsReceiveSave(wGameId, dwUnused, wChunk, wOffset, wTotal, pbChunk)                  \
	((BOOL)D2gameOrdinal10048((DWORD)(wGameId), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))
#endif

#ifndef D2gameGuildsReceiveRoster
#define D2gameGuildsReceiveRoster(wGameId, dwUnused, wChunk, wOffset, wTotal, pbChunk)                \
	((BOOL)D2gameOrdinal10049((DWORD)(wGameId), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))
#endif

#ifndef D2gameGameListFree
#define D2gameGameListFree() \
	((BOOL)D2gameOrdinal10050())
#endif

#ifndef D2gameGameGetFps
#define D2gameGameGetFps() \
	D2gameOrdinal10051()
#endif

#ifndef D2gameArenaGetUnwrittenValueRaw
#define D2gameArenaGetUnwrittenValueRaw D2gameOrdinal10001
#endif
#ifndef D2gameGameSetDataTableRaw
#define D2gameGameSetDataTableRaw D2gameOrdinal10002
#endif
#ifndef D2gameGameProcessMessagesRaw
#define D2gameGameProcessMessagesRaw D2gameOrdinal10003
#endif
#ifndef D2gameGameUpdateAllRaw
#define D2gameGameUpdateAllRaw D2gameOrdinal10004
#endif
#ifndef D2gameGameSendAllRaw
#define D2gameGameSendAllRaw D2gameOrdinal10005
#endif
#ifndef D2gameGameCloseAllRaw
#define D2gameGameCloseAllRaw D2gameOrdinal10006
#endif
#ifndef D2gameGameReceiveDataRaw
#define D2gameGameReceiveDataRaw D2gameOrdinal10007
#endif
#ifndef D2gameGameSetFpsRaw
#define D2gameGameSetFpsRaw D2gameOrdinal10008
#endif
#ifndef D2gameGameSetStartActRaw
#define D2gameGameSetStartActRaw D2gameOrdinal10009
#endif
#ifndef D2gameGameSetSeedRaw
#define D2gameGameSetSeedRaw D2gameOrdinal10010
#endif
#ifndef D2gameGameGetFirstSeedRaw
#define D2gameGameGetFirstSeedRaw D2gameOrdinal10011
#endif
#ifndef D2gameGameGetCountRaw
#define D2gameGameGetCountRaw D2gameOrdinal10012
#endif
#ifndef D2gameGameGetNumClientsRaw
#define D2gameGameGetNumClientsRaw D2gameOrdinal10013
#endif
#ifndef D2gameGameGetInfoRaw
#define D2gameGameGetInfoRaw D2gameOrdinal10014
#endif
#ifndef D2gameGameGetIdsRaw
#define D2gameGameGetIdsRaw D2gameOrdinal10015
#endif
#ifndef D2gameGameCountPlayersRaw
#define D2gameGameCountPlayersRaw D2gameOrdinal10016
#endif
#ifndef D2gameGameGetPlayerInfoRaw
#define D2gameGameGetPlayerInfoRaw D2gameOrdinal10017
#endif
#ifndef D2gameGameGetUnitInfoRaw
#define D2gameGameGetUnitInfoRaw D2gameOrdinal10018
#endif
#ifndef D2gameGameCountUnitClassesRaw
#define D2gameGameCountUnitClassesRaw D2gameOrdinal10019
#endif
#ifndef D2gameGameCountAllUnitsRaw
#define D2gameGameCountAllUnitsRaw D2gameOrdinal10020
#endif
#ifndef D2gameGameBroadcastRaw
#define D2gameGameBroadcastRaw D2gameOrdinal10021
#endif
#ifndef D2gameGameSendTextRaw
#define D2gameGameSendTextRaw D2gameOrdinal10022
#endif
#ifndef D2gameGameSetEventCallbacksRaw
#define D2gameGameSetEventCallbacksRaw D2gameOrdinal10023
#endif
#ifndef D2gameGameKickClientRaw
#define D2gameGameKickClientRaw D2gameOrdinal10024
#endif
#ifndef D2gameDebugFindUnitRaw
#define D2gameDebugFindUnitRaw D2gameOrdinal10025
#endif
#ifndef D2gameDebugGetActRaw
#define D2gameDebugGetActRaw D2gameOrdinal10026
#endif
#ifndef D2gameDebugCountMonstersRaw
#define D2gameDebugCountMonstersRaw D2gameOrdinal10027
#endif
#ifndef D2gameDebugFindRoomRaw
#define D2gameDebugFindRoomRaw D2gameOrdinal10028
#endif
#ifndef D2gamePlrSaveCharacterStdRaw
#define D2gamePlrSaveCharacterStdRaw D2gameOrdinal10029
#endif
#ifndef D2gameSUnitDmgRollRangeRaw
#define D2gameSUnitDmgRollRangeRaw D2gameOrdinal10033
#endif
#ifndef D2gameQuestsClearGateRaw
#define D2gameQuestsClearGateRaw D2gameOrdinal10035
#endif
#ifndef D2gamePlrMsgSetSaveEnabledRaw
#define D2gamePlrMsgSetSaveEnabledRaw D2gameOrdinal10036
#endif
#ifndef D2gameQuestsGetPickedSetRaw
#define D2gameQuestsGetPickedSetRaw D2gameOrdinal10037
#endif
#ifndef D2gameQuestsTestQuestRaw
#define D2gameQuestsTestQuestRaw D2gameOrdinal10038
#endif
#ifndef D2gameTaskInitTimerRaw
#define D2gameTaskInitTimerRaw D2gameOrdinal10039
#endif
#ifndef D2gameTaskFreeQueuesRaw
#define D2gameTaskFreeQueuesRaw D2gameOrdinal10040
#endif
#ifndef D2gameTaskCreateQueueRaw
#define D2gameTaskCreateQueueRaw D2gameOrdinal10041
#endif
#ifndef D2gameTaskQueueGameRaw
#define D2gameTaskQueueGameRaw D2gameOrdinal10042
#endif
#ifndef D2gameTaskGetDueRaw
#define D2gameTaskGetDueRaw D2gameOrdinal10043
#endif
#ifndef D2gameTaskGetWaitRaw
#define D2gameTaskGetWaitRaw D2gameOrdinal10044
#endif
#ifndef D2gameTaskProcessGameRaw
#define D2gameTaskProcessGameRaw D2gameOrdinal10045
#endif
#ifndef D2gameGameServerInitRaw
#define D2gameGameServerInitRaw D2gameOrdinal10046
#endif
#ifndef D2gameGameCreateRaw
#define D2gameGameCreateRaw D2gameOrdinal10047
#endif
#ifndef D2gameGuildsReceiveSaveRaw
#define D2gameGuildsReceiveSaveRaw D2gameOrdinal10048
#endif
#ifndef D2gameGuildsReceiveRosterRaw
#define D2gameGuildsReceiveRosterRaw D2gameOrdinal10049
#endif
#ifndef D2gameGameListFreeRaw
#define D2gameGameListFreeRaw D2gameOrdinal10050
#endif
#ifndef D2gameGameGetFpsRaw
#define D2gameGameGetFpsRaw D2gameOrdinal10051
#endif

#endif
