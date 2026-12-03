#ifndef MATCHC_STORM_IMPORTS_WRAPPERS_H
#define MATCHC_STORM_IMPORTS_WRAPPERS_H

#include "StormImports.h"
#include "StormAll.imports.h"

#ifndef StormSNetCreateGame
#define StormSNetCreateGame(pszGameName, pszGamePassword, pszGameDescription, dwGameCategory, pGameData, \
	dwGameDataBytes, dwMaxPlayers, pszPlayerName, pszPlayerDescription, pdwPlayerId)                     \
	((BOOL)StormOrdinal101((DWORD)(pszGameName), (DWORD)(pszGamePassword), (DWORD)(pszGameDescription),  \
		(DWORD)(dwGameCategory), (DWORD)(pGameData), (DWORD)(dwGameDataBytes), (DWORD)(dwMaxPlayers),    \
		(DWORD)(pszPlayerName), (DWORD)(pszPlayerDescription), (DWORD)(pdwPlayerId)))
#endif

#ifndef StormSNetDestroy
#define StormSNetDestroy() \
	((BOOL)StormOrdinal102())
#endif

#ifndef StormSNetEnumDevices
#define StormSNetEnumDevices(pfnCallback) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal103)((DWORD)(pfnCallback)))
#endif

#ifndef StormSNetEnumGames
#define StormSNetEnumGames(dwCategoryBits, dwCategoryMask, pfnCallback, pdwHintNextCall)               \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD, DWORD, void *))StormOrdinal104)((DWORD)(dwCategoryBits), \
		(DWORD)(dwCategoryMask), (DWORD)(pfnCallback), (void *)(pdwHintNextCall)))
#endif

#ifndef StormSNetEnumProviders
#define StormSNetEnumProviders(ptMinCaps, pfnCallback) \
	((BOOL)StormOrdinal105((DWORD)(ptMinCaps), (DWORD)(pfnCallback)))
#endif

#ifndef StormSNetDropPlayer
#define StormSNetDropPlayer(dwPlayer, dwFlags) \
	((BOOL)StormOrdinal106((DWORD)(dwPlayer), (DWORD)(dwFlags)))
#endif

#ifndef StormSNetGetGameInfo
#define StormSNetGetGameInfo(dwType, pBuffer, dwBufferBytes, pdwBytesWritten)         \
	((BOOL)StormOrdinal107((DWORD)(dwType), (DWORD)(pBuffer), (DWORD)(dwBufferBytes), \
		(DWORD)(pdwBytesWritten)))
#endif

#ifndef StormSNetGetNetworkLatency
#define StormSNetGetNetworkLatency(dwType, pdwResult) \
	((BOOL)StormOrdinal108((DWORD)(dwType), (DWORD)(pdwResult)))
#endif

#ifndef StormSNetGetNumPlayers
#define StormSNetGetNumPlayers(pdwFirstPlayer, pdwLastPlayer, pdwActivePlayers) \
	((BOOL)StormOrdinal109((DWORD)(pdwFirstPlayer), (DWORD)(pdwLastPlayer), (DWORD)(pdwActivePlayers)))
#endif

#ifndef StormSNetGetOwnerTurnsWaiting
#define StormSNetGetOwnerTurnsWaiting(pdwTurns) \
	((BOOL)StormOrdinal110((DWORD)(pdwTurns)))
#endif

#ifndef StormSNetGetPerformanceData
#define StormSNetGetPerformanceData(dwCounter, pdwValue, pdwType, pdwScale, ptTime, ptFrequency)       \
	((BOOL)StormOrdinal111((DWORD)(dwCounter), (DWORD)(pdwValue), (DWORD)(pdwType), (DWORD)(pdwScale), \
		(DWORD)(ptTime), (DWORD)(ptFrequency)))
#endif

#ifndef StormSNetGetPlayerCaps
#define StormSNetGetPlayerCaps(dwPlayer, ptCaps) \
	((BOOL)StormOrdinal112((DWORD)(dwPlayer), (DWORD)(ptCaps)))
#endif

#ifndef StormSNetGetPlayerName
#define StormSNetGetPlayerName(dwPlayer, pszName, dwNameChars) \
	((BOOL)StormOrdinal113((DWORD)(dwPlayer), (DWORD)(pszName), (DWORD)(dwNameChars)))
#endif

#ifndef StormSNetGetProviderCaps
#define StormSNetGetProviderCaps(ptCaps) \
	((BOOL)StormOrdinal114((DWORD)(ptCaps)))
#endif

#ifndef StormSNetGetTurnsInTransit
#define StormSNetGetTurnsInTransit(pdwTurns) \
	((BOOL)StormOrdinal115((DWORD)(pdwTurns)))
#endif

#ifndef StormSNetInitializeDevice
#define StormSNetInitializeDevice(dwDeviceId, ptApp, ptUser, ptUi, ptVer)                       \
	((BOOL)StormOrdinal116((DWORD)(dwDeviceId), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), \
		(DWORD)(ptVer)))
#endif

#ifndef StormSNetInitializeProvider
#define StormSNetInitializeProvider(dwProviderId, ptApp, ptUser, ptUi, ptVer)                     \
	((BOOL)StormOrdinal117((DWORD)(dwProviderId), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), \
		(DWORD)(ptVer)))
#endif

#ifndef StormSNetJoinGame
#define StormSNetJoinGame(dwGameId, pszGameName, pszGamePassword, pszPlayerName, pszPlayerDescription, \
	pdwPlayerId)                                                                                       \
	((BOOL)StormOrdinal118((DWORD)(dwGameId), (DWORD)(pszGameName), (DWORD)(pszGamePassword),          \
		(DWORD)(pszPlayerName), (DWORD)(pszPlayerDescription), (DWORD)(pdwPlayerId)))
#endif

#ifndef StormSNetLeaveGame
#define StormSNetLeaveGame(dwExitCode) \
	((BOOL)StormOrdinal119((DWORD)(dwExitCode)))
#endif

#ifndef StormSNetPerformUpgrade
#define StormSNetPerformUpgrade(pdwStatus) \
	((BOOL)StormOrdinal120((DWORD)(pdwStatus)))
#endif

#ifndef StormSNetReceiveMessage
#define StormSNetReceiveMessage(pdwPlayer, ppData, pdwBytes) \
	((BOOL)StormOrdinal121((DWORD)(pdwPlayer), (DWORD)(ppData), (DWORD)(pdwBytes)))
#endif

#ifndef StormSNetReceiveTurns
#define StormSNetReceiveTurns(dwFirstPlayer, dwNumPlayers, ppData, pdwBytes, pdwStatus)    \
	((BOOL)StormOrdinal122((DWORD)(dwFirstPlayer), (DWORD)(dwNumPlayers), (DWORD)(ppData), \
		(DWORD)(pdwBytes), (DWORD)(pdwStatus)))
#endif

#ifndef StormSNetRegisterEventHandler
#define StormSNetRegisterEventHandler(dwEvent, pfnHandler) \
	((BOOL)StormOrdinal123((DWORD)(dwEvent), (DWORD)(pfnHandler)))
#endif

#ifndef StormSNetResetLatencyMeasurements
#define StormSNetResetLatencyMeasurements() \
	((BOOL)StormOrdinal124())
#endif

#ifndef StormSNetSelectGame
#define StormSNetSelectGame(dwFlags, ptApp, ptUser, ptUi, ptVer, pdwPlayerId)                                \
	((BOOL)StormOrdinal125((DWORD)(dwFlags), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), (DWORD)(ptVer), \
		(DWORD)(pdwPlayerId)))
#endif

#ifndef StormSNetSelectProvider
#define StormSNetSelectProvider(ptMinCaps, ptApp, ptUser, ptUi, ptVer, pdwProviderId)          \
	((BOOL)StormOrdinal126((DWORD)(ptMinCaps), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), \
		(DWORD)(ptVer), (DWORD)(pdwProviderId)))
#endif

#ifndef StormSNetSendMessage
#define StormSNetSendMessage(dwPlayer, pData, dwBytes) \
	((BOOL)StormOrdinal127((DWORD)(dwPlayer), (DWORD)(pData), (DWORD)(dwBytes)))
#endif

#ifndef StormSNetSendTurn
#define StormSNetSendTurn(pData, dwBytes) \
	((BOOL)StormOrdinal128((DWORD)(pData), (DWORD)(dwBytes)))
#endif

#ifndef StormSNetSetBasePlayer
#define StormSNetSetBasePlayer(dwBasePlayer) \
	((BOOL)StormOrdinal129((DWORD)(dwBasePlayer)))
#endif

#ifndef StormSNetSetGameMode
#define StormSNetSetGameMode(dwGameMode) \
	((BOOL)StormOrdinal130((DWORD)(dwGameMode)))
#endif

#ifndef StormSNetUnregisterEventHandler
#define StormSNetUnregisterEventHandler(dwEvent, pfnHandler) \
	((BOOL)StormOrdinal131((DWORD)(dwEvent), (DWORD)(pfnHandler)))
#endif

#ifndef StormSNetEnumGamesEx
#define StormSNetEnumGamesEx(dwCategoryBits, dwCategoryMask, pfnCallback, pdwHintNextCall)         \
	((BOOL)StormOrdinal133((DWORD)(dwCategoryBits), (DWORD)(dwCategoryMask), (DWORD)(pfnCallback), \
		(DWORD)(pdwHintNextCall)))
#endif

#ifndef StormSNetSetServerChatCommand
#define StormSNetSetServerChatCommand(pszCommand) \
	((BOOL)StormOrdinal134((DWORD)(pszCommand)))
#endif

#ifndef StormSNetSendDatagram
#define StormSNetSendDatagram(dwPlayer, pData, dwBytes) \
	((BOOL)StormOrdinal135((DWORD)(dwPlayer), (DWORD)(pData), (DWORD)(dwBytes)))
#endif

#ifndef StormSNetReceiveDatagram
#define StormSNetReceiveDatagram(pdwPlayer, ppData, pdwBytes) \
	((BOOL)StormOrdinal136((DWORD)(pdwPlayer), (DWORD)(ppData), (DWORD)(pdwBytes)))
#endif

#ifndef StormSNetDisconnectAll
#define StormSNetDisconnectAll(dwFlags) \
	((BOOL)StormOrdinal137((DWORD)(dwFlags)))
#endif

#ifndef StormSNetCreateLadderGame
#define StormSNetCreateLadderGame(pszGameName, pszGamePassword, pszGameDescription, dwGameCategory,     \
	dwGameLadder, dwGameFlags, pGameData, dwGameDataBytes, dwMaxPlayers, pszPlayerName,                 \
	pszPlayerDescription, pdwPlayerId)                                                                  \
	((BOOL)StormOrdinal138((DWORD)(pszGameName), (DWORD)(pszGamePassword), (DWORD)(pszGameDescription), \
		(DWORD)(dwGameCategory), (DWORD)(dwGameLadder), (DWORD)(dwGameFlags), (DWORD)(pGameData),       \
		(DWORD)(dwGameDataBytes), (DWORD)(dwMaxPlayers), (DWORD)(pszPlayerName),                        \
		(DWORD)(pszPlayerDescription), (DWORD)(pdwPlayerId)))
#endif

#ifndef StormSNetReportGameResult
#define StormSNetReportGameResult(dwFirstPlayer, dwNumPlayers, pdwResults, pszText1, pszText2) \
	((BOOL)StormOrdinal139((DWORD)(dwFirstPlayer), (DWORD)(dwNumPlayers), (DWORD)(pdwResults), \
		(DWORD)(pszText1), (DWORD)(pszText2)))
#endif

#ifndef StormSNetCheckDataFile
#define StormSNetCheckDataFile(pszFile, pbData, dwDataBytes, pdwResult) \
	((BOOL)StormOrdinal140((DWORD)(pszFile), (DWORD)(pbData), (DWORD)(dwDataBytes), (DWORD)(pdwResult)))
#endif

#ifndef StormSDlgBeginPaint
#define StormSDlgBeginPaint(hWnd, ptPaint) \
	((HDC)StormOrdinal201((DWORD)(hWnd), (DWORD)(ptPaint)))
#endif

#ifndef StormSDlgBltToWindowInclusive
#define StormSDlgBltToWindowInclusive(hWnd, hRgn, nX, nY, pbBits, prc, ptSize, nReserved, dwPattern, dwRop) \
	((BOOL)StormOrdinal202((DWORD)(hWnd), (DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY), (DWORD)(pbBits),         \
		(DWORD)(prc), (DWORD)(ptSize), (DWORD)(nReserved), (DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef StormSDlgCheckTimers
#define StormSDlgCheckTimers() \
	((BOOL)StormOrdinal203())
#endif

#ifndef StormSDlgCreateDialogIndirectParam
#define StormSDlgCreateDialogIndirectParam(hInstance, ptTemplate, hParent, pfnDialog, lParam)             \
	((HWND)StormOrdinal204((DWORD)(hInstance), (DWORD)(ptTemplate), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef StormSDlgCreateDialogParam
#define StormSDlgCreateDialogParam(hInstance, pszName, hParent, pfnDialog, lParam)                     \
	((HWND)StormOrdinal205((DWORD)(hInstance), (DWORD)(pszName), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef StormSDlgDefDialogProc
#define StormSDlgDefDialogProc(hDlg, uMsg, wParam, lParam) \
	((INT_PTR)StormOrdinal206((DWORD)(hDlg), (DWORD)(uMsg), (DWORD)(wParam), (DWORD)(lParam)))
#endif

#ifndef StormSDlgDialogBoxIndirectParam
#define StormSDlgDialogBoxIndirectParam(hInstance, ptTemplate, hParent, pfnDialog, lParam)                   \
	((INT_PTR)StormOrdinal208((DWORD)(hInstance), (DWORD)(ptTemplate), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef StormSDlgDialogBoxParam
#define StormSDlgDialogBoxParam(hInstance, pszName, hParent, pfnDialog, lParam)                           \
	((INT_PTR)StormOrdinal209((DWORD)(hInstance), (DWORD)(pszName), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef StormSDlgDrawBitmap
#define StormSDlgDrawBitmap(hWnd, dwMask, hRgn, nX, nY, prcInset, dwFlags)                          \
	((BOOL)StormOrdinal210((DWORD)(hWnd), (DWORD)(dwMask), (DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(prcInset), (DWORD)(dwFlags)))
#endif

#ifndef StormSDlgEndDialog
#define StormSDlgEndDialog(hDlg, nResult) \
	((BOOL)StormOrdinal211((DWORD)(hDlg), (DWORD)(nResult)))
#endif

#ifndef StormSDlgEndPaint
#define StormSDlgEndPaint(hWnd, ptPaint) \
	((BOOL)StormOrdinal212((DWORD)(hWnd), (DWORD)(ptPaint)))
#endif

#ifndef StormSDlgSetBaseFont
#define StormSDlgSetBaseFont(nValue0, nValue1, nValue2, nValue3, pszFace)                          \
	((BOOL)StormOrdinal214((DWORD)(nValue0), (DWORD)(nValue1), (DWORD)(nValue2), (DWORD)(nValue3), \
		(DWORD)(pszFace)))
#endif

#ifndef StormSDlgSetBitmapInclusive
#define StormSDlgSetBitmapInclusive(hWnd, hParent, pszClass, dwStyle, dwMask, pbBits, prc, nWidth, nHeight, \
	nReserved)                                                                                              \
	((BOOL)StormOrdinal215((DWORD)(hWnd), (DWORD)(hParent), (DWORD)(pszClass), (DWORD)(dwStyle),            \
		(DWORD)(dwMask), (DWORD)(pbBits), (DWORD)(prc), (DWORD)(nWidth), (DWORD)(nHeight),                  \
		(DWORD)(nReserved)))
#endif

#ifndef StormSDlgSetControlBitmaps
#define StormSDlgSetControlBitmaps(hDlg, pnIds, pdwStates, pbBits, ptSize, nLayout, nReserved) \
	((BOOL)StormOrdinal216((DWORD)(hDlg), (DWORD)(pnIds), (DWORD)(pdwStates), (DWORD)(pbBits), \
		(DWORD)(ptSize), (DWORD)(nLayout), (DWORD)(nReserved)))
#endif

#ifndef StormSDlgSetSystemCursor
#define StormSDlgSetSystemCursor(hDlg, hCursor, dwId, pdwOld) \
	((BOOL)StormOrdinal217((DWORD)(hDlg), (DWORD)(hCursor), (DWORD)(dwId), (DWORD)(pdwOld)))
#endif

#ifndef StormSDlgSetCursor
#define StormSDlgSetCursor(pbMask, pbImage, ptSize, dwId) \
	((BOOL)StormOrdinal218((DWORD)(pbMask), (DWORD)(pbImage), (DWORD)(ptSize), (DWORD)(dwId)))
#endif

#ifndef StormSDlgSetTimer
#define StormSDlgSetTimer(hWnd, uId, uPeriod, pfnTimer) \
	((UINT)StormOrdinal219((DWORD)(hWnd), (DWORD)(uId), (DWORD)(uPeriod), (DWORD)(pfnTimer)))
#endif

#ifndef StormSDlgUpdateCursor
#define StormSDlgUpdateCursor() \
	((BOOL)StormOrdinal220())
#endif

#ifndef StormSDlgBltToWindow
#define StormSDlgBltToWindow(hWnd, hRgn, nX, nY, pbBits, prc, ptSize, nReserved, dwPattern, dwRop)  \
	((BOOL)StormOrdinal221((DWORD)(hWnd), (DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY), (DWORD)(pbBits), \
		(DWORD)(prc), (DWORD)(ptSize), (DWORD)(nReserved), (DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef StormSDlgSetBitmap
#define StormSDlgSetBitmap(hWnd, hParent, pszClass, dwStyle, dwMask, pbBits, prc, nWidth, nHeight, \
	nReserved)                                                                                     \
	((BOOL)StormOrdinal222((DWORD)(hWnd), (DWORD)(hParent), (DWORD)(pszClass), (DWORD)(dwStyle),   \
		(DWORD)(dwMask), (DWORD)(pbBits), (DWORD)(prc), (DWORD)(nWidth), (DWORD)(nHeight),         \
		(DWORD)(nReserved)))
#endif

#ifndef StormSDlgSetLocale
#define StormSDlgSetLocale(nCategory, pszLocale) \
	((char *)StormOrdinal223((DWORD)(nCategory), (DWORD)(pszLocale)))
#endif

#ifndef StormSFileAuthenticateArchive
#define StormSFileAuthenticateArchive(hArchive, pdwResult) \
	((BOOL)StormOrdinal251((DWORD)(hArchive), (DWORD)(pdwResult)))
#endif

#ifndef StormSFileCloseArchive
#define StormSFileCloseArchive(hArchive) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal252)((DWORD)(hArchive)))
#endif

#ifndef StormSFileCloseFile
#define StormSFileCloseFile(hFile) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal253)((DWORD)(hFile)))
#endif

#ifndef StormSFileDdaBegin
#define StormSFileDdaBegin(hFile, dwBufferSize, dwFlags) \
	((BOOL)StormOrdinal254((DWORD)(hFile), (DWORD)(dwBufferSize), (DWORD)(dwFlags)))
#endif

#ifndef StormSFileDdaBeginEx
#define StormSFileDdaBeginEx(hFile, dwBufferSize, dwFlags, dwOffset, lVolume, lPan, pBuffer)           \
	((BOOL)StormOrdinal255((DWORD)(hFile), (DWORD)(dwBufferSize), (DWORD)(dwFlags), (DWORD)(dwOffset), \
		(DWORD)(lVolume), (DWORD)(lPan), (DWORD)(pBuffer)))
#endif

#ifndef StormSFileDdaDestroy
#define StormSFileDdaDestroy() \
	((BOOL)((DWORD(__stdcall *)(void))StormOrdinal256)())
#endif

#ifndef StormSFileDdaEnd
#define StormSFileDdaEnd(hFile) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal257)((DWORD)(hFile)))
#endif

#ifndef StormSFileDdaGetPos
#define StormSFileDdaGetPos(hFile, pdwPosition, pdwMaxPosition) \
	((BOOL)StormOrdinal258((DWORD)(hFile), (DWORD)(pdwPosition), (DWORD)(pdwMaxPosition)))
#endif

#ifndef StormSFileDdaGetVolume
#define StormSFileDdaGetVolume(hFile, plVolume, plPan) \
	((BOOL)StormOrdinal259((DWORD)(hFile), (DWORD)(plVolume), (DWORD)(plPan)))
#endif

#ifndef StormSFileDdaInitialize
#define StormSFileDdaInitialize(pDirectSound) \
	((BOOL)StormOrdinal260((DWORD)(pDirectSound)))
#endif

#ifndef StormSFileDdaSetVolume
#define StormSFileDdaSetVolume(hFile, lVolume, lPan)                                                    \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD, DWORD))StormOrdinal261)((DWORD)(hFile), (DWORD)(lVolume), \
		(DWORD)(lPan)))
#endif

#ifndef StormSFileEnableDirectAccess
#define StormSFileEnableDirectAccess(dwFlags) \
	((BOOL)StormOrdinal263((DWORD)(dwFlags)))
#endif

#ifndef StormSFileGetFileArchive
#define StormSFileGetFileArchive(hFile, phArchive) \
	((BOOL)StormOrdinal264((DWORD)(hFile), (DWORD)(phArchive)))
#endif

#ifndef StormSFileGetFileSize
#define StormSFileGetFileSize(hFile, pdwFileSizeHigh) \
	StormOrdinal265((DWORD)(hFile), (DWORD)(pdwFileSizeHigh))
#endif

#ifndef StormSFileOpenArchive
#define StormSFileOpenArchive(pszName, nPriority, dwFlags, phArchive) \
	((BOOL)StormOrdinal266((DWORD)(pszName), (DWORD)(nPriority), (DWORD)(dwFlags), (DWORD)(phArchive)))
#endif

#ifndef StormSFileOpenFile
#define StormSFileOpenFile(pszName, phFile) \
	((BOOL)StormOrdinal267((DWORD)(pszName), (DWORD)(phFile)))
#endif

#ifndef StormSFileOpenFileEx
#define StormSFileOpenFileEx(hArchive, pszName, dwFlags, phFile) \
	((BOOL)StormOrdinal268((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(dwFlags), (DWORD)(phFile)))
#endif

#ifndef StormSFileReadFile
#define StormSFileReadFile(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped)                       \
	((BOOL)StormOrdinal269((DWORD)(hFile), (DWORD)(pBuffer), (DWORD)(dwBytes), (DWORD)(pdwRead), \
		(DWORD)(ptOverlapped)))
#endif

#ifndef StormSFileSetBasePath
#define StormSFileSetBasePath(pszPath) \
	((BOOL)StormOrdinal270((DWORD)(pszPath)))
#endif

#ifndef StormSFileSetFilePointer
#define StormSFileSetFilePointer(hFile, lDistance, plDistanceHigh, dwMethod) \
	StormOrdinal271((DWORD)(hFile), (DWORD)(lDistance), (DWORD)(plDistanceHigh), (DWORD)(dwMethod))
#endif

#ifndef StormSFileSetLocale
#define StormSFileSetLocale(wLocale) \
	StormOrdinal272((DWORD)(wLocale))
#endif

#ifndef StormSFileGetBasePath
#define StormSFileGetBasePath(pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal273((DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef StormSFileSetIoErrorMode
#define StormSFileSetIoErrorMode(dwMode, pfnCallback) \
	((BOOL)StormOrdinal274((DWORD)(dwMode), (DWORD)(pfnCallback)))
#endif

#ifndef StormSFileGetArchiveName
#define StormSFileGetArchiveName(hArchive, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal275((DWORD)(hArchive), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef StormSFileGetFileName
#define StormSFileGetFileName(hFile, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal276((DWORD)(hFile), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef StormSFileGetArchiveInfo
#define StormSFileGetArchiveInfo(hArchive, pnPriority, pfCdRom) \
	((BOOL)StormOrdinal277((DWORD)(hArchive), (DWORD)(pnPriority), (DWORD)(pfCdRom)))
#endif

#ifndef StormSFileSetPlatform
#define StormSFileSetPlatform(bPlatform) \
	StormOrdinal278((DWORD)(bPlatform))
#endif

#ifndef StormSFileLoadFile
#define StormSFileLoadFile(pszName, ppBuffer, pdwSize, dwExtra, ptOverlapped)                       \
	((BOOL)StormOrdinal279((DWORD)(pszName), (DWORD)(ppBuffer), (DWORD)(pdwSize), (DWORD)(dwExtra), \
		(DWORD)(ptOverlapped)))
#endif

#ifndef StormSFileUnloadFile
#define StormSFileUnloadFile(pBuffer) \
	((BOOL)StormOrdinal280((DWORD)(pBuffer)))
#endif

#ifndef StormSFileLoadFileFrom
#define StormSFileLoadFileFrom(hArchive, pszName, ppBuffer, pdwSize, dwExtra, dwFlags, ptOverlapped) \
	((BOOL)StormOrdinal281((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(ppBuffer), (DWORD)(pdwSize), \
		(DWORD)(dwExtra), (DWORD)(dwFlags), (DWORD)(ptOverlapped)))
#endif

#ifndef StormSFilePrioritizeRequest
#define StormSFilePrioritizeRequest(pKey, fUrgent) \
	StormOrdinal282((DWORD)(pKey), (DWORD)(fUrgent))
#endif

#ifndef StormSFileCancelRequest
#define StormSFileCancelRequest(pKey) \
	((BOOL)StormOrdinal283((DWORD)(pKey)))
#endif

#ifndef StormSFileSetAsyncRate
#define StormSFileSetAsyncRate(dwRate) \
	StormOrdinal284((DWORD)(dwRate))
#endif

#ifndef StormSFileSetDataChunkSize
#define StormSFileSetDataChunkSize(dwSize) \
	StormOrdinal285((DWORD)(dwSize))
#endif

#ifndef StormSFileEnableSeekOptimization
#define StormSFileEnableSeekOptimization(fEnable) \
	StormOrdinal286((DWORD)(fEnable))
#endif

#ifndef StormSFileReadFileEx
#define StormSFileReadFileEx(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped, ptCallback)         \
	((BOOL)StormOrdinal287((DWORD)(hFile), (DWORD)(pBuffer), (DWORD)(dwBytes), (DWORD)(pdwRead), \
		(DWORD)(ptOverlapped), (DWORD)(ptCallback)))
#endif

#ifndef StormSFileCancelRequestEx
#define StormSFileCancelRequestEx(pKey) \
	((BOOL)StormOrdinal288((DWORD)(pKey)))
#endif

#ifndef StormDestroy
#define StormDestroy() \
	((BOOL)StormOrdinal301())
#endif

#ifndef StormGetInstance
#define StormGetInstance() \
	((HINSTANCE)StormOrdinal302())
#endif

#ifndef StormGetOption
#define StormGetOption(dwOption, pValue, pdwSize) \
	((BOOL)StormOrdinal303((DWORD)(dwOption), (DWORD)(pValue), (DWORD)(pdwSize)))
#endif

#ifndef StormSetOption
#define StormSetOption(dwOption, pValue, dwSize) \
	((BOOL)StormOrdinal304((DWORD)(dwOption), (DWORD)(pValue), (DWORD)(dwSize)))
#endif

#ifndef StormSBltROP3Pattern
#define StormSBltROP3Pattern(dwRop, pszBuffer, dwBufferSize, fSolid) \
	((BOOL)StormOrdinal312((DWORD)(dwRop), (DWORD)(pszBuffer), (DWORD)(dwBufferSize), (DWORD)(fSolid)))
#endif

#ifndef StormSBltROP3Block
#define StormSBltROP3Block(pbDest, pbSource, nWidth, nHeight, nDestPitch, nSourcePitch, dwPattern, dwRop) \
	((BOOL)StormOrdinal313((DWORD)(pbDest), (DWORD)(pbSource), (DWORD)(nWidth), (DWORD)(nHeight),         \
		(DWORD)(nDestPitch), (DWORD)(nSourcePitch), (DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef StormSBltROP3Clipped
#define StormSBltROP3Clipped(pbDest, prcDest, ptDestSize, nDestPitch, pbSource, prcSource, ptSourceSize, \
	nSourcePitch, dwPattern, dwRop)                                                                      \
	((BOOL)StormOrdinal314((DWORD)(pbDest), (DWORD)(prcDest), (DWORD)(ptDestSize), (DWORD)(nDestPitch),  \
		(DWORD)(pbSource), (DWORD)(prcSource), (DWORD)(ptSourceSize), (DWORD)(nSourcePitch),             \
		(DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef StormSBltROP3Tiled
#define StormSBltROP3Tiled(pbDest, prcDest, nDestPitch, pbSource, prcSource, nSourcePitch, nX, nY,    \
	dwPattern, dwRop)                                                                                 \
	((BOOL)StormOrdinal315((DWORD)(pbDest), (DWORD)(prcDest), (DWORD)(nDestPitch), (DWORD)(pbSource), \
		(DWORD)(prcSource), (DWORD)(nSourcePitch), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern),      \
		(DWORD)(dwRop)))
#endif

#ifndef StormSBmpDecodeImage
#define StormSBmpDecodeImage(dwType, pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, \
	pdwBitDepth)                                                                                        \
	((BOOL)StormOrdinal321((DWORD)(dwType), (DWORD)(pbData), (DWORD)(dwSize), (DWORD)(pPalette),        \
		(DWORD)(pbDest), (DWORD)(dwDestSize), (DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))
#endif

#ifndef StormSBmpLoadImage
#define StormSBmpLoadImage(pszName, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth)   \
	((BOOL)StormOrdinal323((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(pbDest), (DWORD)(dwDestSize), \
		(DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))
#endif

#ifndef StormSBmpSaveImage
#define StormSBmpSaveImage(pszName, pPalette, pbBuffer, nWidth, nHeight, dwBitDepth)                \
	((BOOL)StormOrdinal324((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(pbBuffer), (DWORD)(nWidth), \
		(DWORD)(nHeight), (DWORD)(dwBitDepth)))
#endif

#ifndef StormSBmpAllocLoadImage
#define StormSBmpAllocLoadImage(pszName, pPalette, ppbBuffer, pdwWidth, pdwHeight, pdwBitDepth,        \
	dwRequestedDepth, pfnAlloc)                                                                        \
	((BOOL)StormOrdinal325((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(ppbBuffer), (DWORD)(pdwWidth), \
		(DWORD)(pdwHeight), (DWORD)(pdwBitDepth), (DWORD)(dwRequestedDepth), (DWORD)(pfnAlloc)))
#endif

#ifndef StormSBmpSaveImageStride
#define StormSBmpSaveImageStride(pszName, pPalette, pbBuffer, nWidth, nHeight, dwBitDepth, dwStride) \
	((BOOL)StormOrdinal326((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(pbBuffer), (DWORD)(nWidth),  \
		(DWORD)(nHeight), (DWORD)(dwBitDepth), (DWORD)(dwStride)))
#endif

#ifndef StormSCodeDelete
#define StormSCodeDelete(hCode) \
	((BOOL)StormOrdinal332((DWORD)(hCode)))
#endif

#ifndef StormSCodeGetListing
#define StormSCodeGetListing(pszCode, pszBuffer, dwBufferSize) \
	((BOOL)StormOrdinal335((DWORD)(pszCode), (DWORD)(pszBuffer), (DWORD)(dwBufferSize)))
#endif

#ifndef StormSDrawInitialize
#define StormSDrawInitialize(hInstance, pszClass, pszTitle, pfnWndProc, nScheme, nWidth, nHeight, nBitDepth) \
	((BOOL)StormOrdinal341((DWORD)(hInstance), (DWORD)(pszClass), (DWORD)(pszTitle), (DWORD)(pfnWndProc),    \
		(DWORD)(nScheme), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(nBitDepth)))
#endif

#ifndef StormSDrawCaptureScreen
#define StormSDrawCaptureScreen(pszName) \
	((BOOL)StormOrdinal342((DWORD)(pszName)))
#endif

#ifndef StormSDrawClearSurface
#define StormSDrawClearSurface(nSurface) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal343)((DWORD)(nSurface)))
#endif

#ifndef StormSDrawDestroy
#define StormSDrawDestroy() \
	((BOOL)StormOrdinal344())
#endif

#ifndef StormSDrawFlipPage
#define StormSDrawFlipPage() \
	((BOOL)StormOrdinal345())
#endif

#ifndef StormSDrawGetFrameWindow
#define StormSDrawGetFrameWindow(phWnd) \
	((HWND)StormOrdinal346((DWORD)(phWnd)))
#endif

#ifndef StormSDrawGetObjects
#define StormSDrawGetObjects(pptDraw, pptPrimary, pptBack, pptSystem, pptAlternate, pptPalette, phPalette) \
	((BOOL)StormOrdinal347((DWORD)(pptDraw), (DWORD)(pptPrimary), (DWORD)(pptBack), (DWORD)(pptSystem),    \
		(DWORD)(pptAlternate), (DWORD)(pptPalette), (DWORD)(phPalette)))
#endif

#ifndef StormSDrawGetScreenSize
#define StormSDrawGetScreenSize(pnWidth, pnHeight, pnBitDepth) \
	((BOOL)StormOrdinal348((DWORD)(pnWidth), (DWORD)(pnHeight), (DWORD)(pnBitDepth)))
#endif

#ifndef StormSDrawGetServiceLevel
#define StormSDrawGetServiceLevel(pdwLevel) \
	((BOOL)StormOrdinal349((DWORD)(pdwLevel)))
#endif

#ifndef StormSDrawLockSurface
#define StormSDrawLockSurface(nSurface, prc, ppbBits, pnPitch, dwFlags)                         \
	((BOOL)StormOrdinal350((DWORD)(nSurface), (DWORD)(prc), (DWORD)(ppbBits), (DWORD)(pnPitch), \
		(DWORD)(dwFlags)))
#endif

#ifndef StormSDrawManualInitialize
#define StormSDrawManualInitialize(hWnd, ptDraw, ptPrimary, ptBack, ptSystem, ptAlternate, ptPalette, \
	hPalette)                                                                                         \
	((BOOL)StormOrdinal351((DWORD)(hWnd), (DWORD)(ptDraw), (DWORD)(ptPrimary), (DWORD)(ptBack),       \
		(DWORD)(ptSystem), (DWORD)(ptAlternate), (DWORD)(ptPalette), (DWORD)(hPalette)))
#endif

#ifndef StormSDrawMessageBox
#define StormSDrawMessageBox(pszText, pszCaption, uType) \
	((int)StormOrdinal352((DWORD)(pszText), (DWORD)(pszCaption), (DWORD)(uType)))
#endif

#ifndef StormSDrawPostClose
#define StormSDrawPostClose() \
	((BOOL)StormOrdinal353())
#endif

#ifndef StormSDrawRealizePalette
#define StormSDrawRealizePalette() \
	((BOOL)StormOrdinal354())
#endif

#ifndef StormSDrawSelectGdiSurface
#define StormSDrawSelectGdiSurface(fGdi, fCopy) \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD))StormOrdinal355)((DWORD)(fGdi), (DWORD)(fCopy)))
#endif

#ifndef StormSDrawUnlockSurface
#define StormSDrawUnlockSurface(nSurface, pbBits, dwRects, prcRects) \
	((BOOL)StormOrdinal356((DWORD)(nSurface), (DWORD)(pbBits), (DWORD)(dwRects), (DWORD)(prcRects)))
#endif

#ifndef StormSDrawUpdatePalette
#define StormSDrawUpdatePalette(dwFirst, dwCount, ptEntries, fAll) \
	((BOOL)StormOrdinal357((DWORD)(dwFirst), (DWORD)(dwCount), (DWORD)(ptEntries), (DWORD)(fAll)))
#endif

#ifndef StormSDrawUpdateScreen
#define StormSDrawUpdateScreen(prc) \
	((BOOL)StormOrdinal358((DWORD)(prc)))
#endif

#ifndef StormSDrawWaitVerticalBlank
#define StormSDrawWaitVerticalBlank() \
	((BOOL)((DWORD(__cdecl *)(void))StormOrdinal359)())
#endif

#ifndef StormSEvtDispatch
#define StormSEvtDispatch(dwType, dwSubtype, dwId, pData)                                      \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD, DWORD, void *))StormOrdinal372)((DWORD)(dwType), \
		(DWORD)(dwSubtype), (DWORD)(dwId), (void *)(pData)))
#endif

#ifndef StormSEvtRegisterHandler
#define StormSEvtRegisterHandler(dwType, dwSubtype, dwId, dwFlags, pfnHandler)                   \
	((BOOL)StormOrdinal373((DWORD)(dwType), (DWORD)(dwSubtype), (DWORD)(dwId), (DWORD)(dwFlags), \
		(DWORD)(pfnHandler)))
#endif

#ifndef StormSEvtUnregisterHandler
#define StormSEvtUnregisterHandler(dwType, dwSubtype, dwId, pfnHandler) \
	((BOOL)StormOrdinal374((DWORD)(dwType), (DWORD)(dwSubtype), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSEvtUnregisterType
#define StormSEvtUnregisterType(dwType, dwSubtype) \
	((BOOL)StormOrdinal375((DWORD)(dwType), (DWORD)(dwSubtype)))
#endif

#ifndef StormSEvtPopState
#define StormSEvtPopState(dwType, dwSubtype) \
	((BOOL)StormOrdinal376((DWORD)(dwType), (DWORD)(dwSubtype)))
#endif

#ifndef StormSEvtPushState
#define StormSEvtPushState(dwType, dwSubtype) \
	((BOOL)StormOrdinal377((DWORD)(dwType), (DWORD)(dwSubtype)))
#endif

#ifndef StormSEvtBreakHandlerChain
#define StormSEvtBreakHandlerChain(pData) \
	((BOOL)StormOrdinal378((DWORD)(pData)))
#endif

#ifndef StormSGdiBitBlt
#define StormSGdiBitBlt(pbDest, nX, nY, pbSource, prcSource, nSourceWidth, nSourceHeight, dwColor, dwRop)    \
	((BOOL)StormOrdinal381((DWORD)(pbDest), (DWORD)(nX), (DWORD)(nY), (DWORD)(pbSource), (DWORD)(prcSource), \
		(DWORD)(nSourceWidth), (DWORD)(nSourceHeight), (DWORD)(dwColor), (DWORD)(dwRop)))
#endif

#ifndef StormSGdiCreateFont
#define StormSGdiCreateFont(pbBits, nWidth, nHeight, nBitDepth, nCellWidth, nCellHeight, ptChars, pptFont) \
	((BOOL)StormOrdinal382((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(nBitDepth),         \
		(DWORD)(nCellWidth), (DWORD)(nCellHeight), (DWORD)(ptChars), (DWORD)(pptFont)))
#endif

#ifndef StormSGdiDeleteObject
#define StormSGdiDeleteObject(ptObj) \
	((BOOL)StormOrdinal383((DWORD)(ptObj)))
#endif

#ifndef StormSGdiExtTextOut
#define StormSGdiExtTextOut(pbDest, nX, nY, prcClip, dwColor, nForeground, nBackground, pszText, nLength) \
	((BOOL)StormOrdinal385((DWORD)(pbDest), (DWORD)(nX), (DWORD)(nY), (DWORD)(prcClip), (DWORD)(dwColor), \
		(DWORD)(nForeground), (DWORD)(nBackground), (DWORD)(pszText), (DWORD)(nLength)))
#endif

#ifndef StormSGdiImportFont
#define StormSGdiImportFont(hFont, pptFont) \
	((BOOL)StormOrdinal386((DWORD)(hFont), (DWORD)(pptFont)))
#endif

#ifndef StormSGdiLoadFont
#define StormSGdiLoadFont(pszName, nCellWidth, nCellHeight, nFixed, ptChars, pptFont)                    \
	((BOOL)StormOrdinal387((DWORD)(pszName), (DWORD)(nCellWidth), (DWORD)(nCellHeight), (DWORD)(nFixed), \
		(DWORD)(ptChars), (DWORD)(pptFont)))
#endif

#ifndef StormSGdiRectangle
#define StormSGdiRectangle(pbDest, nLeft, nTop, nRight, nBottom, dwColor)                   \
	((BOOL)StormOrdinal388((DWORD)(pbDest), (DWORD)(nLeft), (DWORD)(nTop), (DWORD)(nRight), \
		(DWORD)(nBottom), (DWORD)(dwColor)))
#endif

#ifndef StormSGdiSelectObject
#define StormSGdiSelectObject(ptObj) \
	((BOOL)StormOrdinal389((DWORD)(ptObj)))
#endif

#ifndef StormSGdiSetPitch
#define StormSGdiSetPitch(nPitch) \
	((BOOL)StormOrdinal390((DWORD)(nPitch)))
#endif

#ifndef StormSGdiTextOut
#define StormSGdiTextOut(pbDest, nX, nY, dwColor, pszText, nLength)                                       \
	((BOOL)StormOrdinal391((DWORD)(pbDest), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(pszText), \
		(DWORD)(nLength)))
#endif

#ifndef StormSGdiGetTextExtent
#define StormSGdiGetTextExtent(pszText, nLength, ptSize) \
	((BOOL)StormOrdinal393((DWORD)(pszText), (DWORD)(nLength), (DWORD)(ptSize)))
#endif

#ifndef StormSMemAlloc
#define StormSMemAlloc(dwBytes, pszFile, nLine, dwFlags) \
	((void *)StormOrdinal401((DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))
#endif

#ifndef StormSMemFree
#define StormSMemFree(pMemory, pszFile, nLine, dwFlags) \
	((BOOL)StormOrdinal403((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))
#endif

#ifndef StormSMemGetSize
#define StormSMemGetSize(pMemory, pszFile, nLine) \
	StormOrdinal404((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef StormSMemReAlloc
#define StormSMemReAlloc(pMemory, dwBytes, pszFile, nLine, dwFlags)                                \
	((void *)StormOrdinal405((DWORD)(pMemory), (DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), \
		(DWORD)(dwFlags)))
#endif

#ifndef StormSMsgDispatchMessage
#define StormSMsgDispatchMessage(hWnd, uMsg, wParam, lParam, pfHandled, plResult)          \
	((BOOL)StormOrdinal412((DWORD)(hWnd), (DWORD)(uMsg), (DWORD)(wParam), (DWORD)(lParam), \
		(DWORD)(pfHandled), (DWORD)(plResult)))
#endif

#ifndef StormSMsgRunMessageLoop
#define StormSMsgRunMessageLoop(pfnIdle, fCleanup) \
	((int)StormOrdinal413((DWORD)(pfnIdle), (DWORD)(fCleanup)))
#endif

#ifndef StormSMsgRegisterCommand
#define StormSMsgRegisterCommand(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal414((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgRegisterKeyDown
#define StormSMsgRegisterKeyDown(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal415((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgRegisterKeyUp
#define StormSMsgRegisterKeyUp(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal416((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgRegisterMessage
#define StormSMsgRegisterMessage(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal417((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgPopRegisterState
#define StormSMsgPopRegisterState(hWnd) \
	((BOOL)StormOrdinal418((DWORD)(hWnd)))
#endif

#ifndef StormSMsgPushRegisterState
#define StormSMsgPushRegisterState(hWnd) \
	((BOOL)StormOrdinal419((DWORD)(hWnd)))
#endif

#ifndef StormSRegLoadData
#define StormSRegLoadData(pszKey, pszValue, dwFlags, pData, dwBufferSize, pdwDataSize)           \
	((BOOL)StormOrdinal421((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pData), \
		(DWORD)(dwBufferSize), (DWORD)(pdwDataSize)))
#endif

#ifndef StormSRegLoadString
#define StormSRegLoadString(pszKey, pszValue, dwFlags, pszBuffer, dwBufferChars)                     \
	((BOOL)StormOrdinal422((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszBuffer), \
		(DWORD)(dwBufferChars)))
#endif

#ifndef StormSRegLoadValue
#define StormSRegLoadValue(pszKey, pszValue, dwFlags, pdwValue) \
	((BOOL)StormOrdinal423((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pdwValue)))
#endif

#ifndef StormSRegSaveData
#define StormSRegSaveData(pszKey, pszValue, dwFlags, pData, dwDataSize)                          \
	((BOOL)StormOrdinal424((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pData), \
		(DWORD)(dwDataSize)))
#endif

#ifndef StormSRegSaveString
#define StormSRegSaveString(pszKey, pszValue, dwFlags, pszString) \
	((BOOL)StormOrdinal425((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszString)))
#endif

#ifndef StormSRegSaveValue
#define StormSRegSaveValue(pszKey, pszValue, dwFlags, dwValue) \
	((BOOL)StormOrdinal426((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(dwValue)))
#endif

#ifndef StormSRegGetBaseKey
#define StormSRegGetBaseKey(dwFlags, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal427((DWORD)(dwFlags), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef StormSRegDeleteValue
#define StormSRegDeleteValue(pszKey, pszValue, dwFlags) \
	((BOOL)StormOrdinal428((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags)))
#endif

#ifndef StormSTransBlt
#define StormSTransBlt(pbSurface, nX, nY, nPitch, ptTrans) \
	((BOOL)StormOrdinal431((DWORD)(pbSurface), (DWORD)(nX), (DWORD)(nY), (DWORD)(nPitch), (DWORD)(ptTrans)))
#endif

#ifndef StormSTransBltUsingRuns
#define StormSTransBltUsingRuns(pbDest, pbSource, nDestPitch, nSourcePitch, ptTrans)                       \
	((BOOL)StormOrdinal432((DWORD)(pbDest), (DWORD)(pbSource), (DWORD)(nDestPitch), (DWORD)(nSourcePitch), \
		(DWORD)(ptTrans)))
#endif

#ifndef StormSTransCreateInclusive
#define StormSTransCreateInclusive(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal433((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth),    \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransDelete
#define StormSTransDelete(ptTrans) \
	((BOOL)StormOrdinal434((DWORD)(ptTrans)))
#endif

#ifndef StormSTransDuplicate
#define StormSTransDuplicate(ptSource, pptTrans) \
	((BOOL)StormOrdinal436((DWORD)(ptSource), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransIntersectDirtyArray
#define StormSTransIntersectDirtyArray(ptTrans, pbDirty, bMask, pptTrans) \
	((BOOL)StormOrdinal437((DWORD)(ptTrans), (DWORD)(pbDirty), (DWORD)(bMask), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransInvertMask
#define StormSTransInvertMask(ptSource, pptTrans) \
	((BOOL)StormOrdinal438((DWORD)(ptSource), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransLoadInclusive
#define StormSTransLoadInclusive(pszName, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal439((DWORD)(pszName), (DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransSetDirtyArrayInfo
#define StormSTransSetDirtyArrayInfo(nScreenWidth, nScreenHeight, nCellWidth, nCellHeight)     \
	((BOOL)StormOrdinal440((DWORD)(nScreenWidth), (DWORD)(nScreenHeight), (DWORD)(nCellWidth), \
		(DWORD)(nCellHeight)))
#endif

#ifndef StormSTransUpdateDirtyArray
#define StormSTransUpdateDirtyArray(pbDirty, bMask, nX, nY, ptTrans, dwReserved)                         \
	((BOOL)StormOrdinal441((DWORD)(pbDirty), (DWORD)(bMask), (DWORD)(nX), (DWORD)(nY), (DWORD)(ptTrans), \
		(DWORD)(dwReserved)))
#endif

#ifndef StormSTransIsPixelInMask
#define StormSTransIsPixelInMask(ptTrans, nX, nY) \
	((BOOL)StormOrdinal442((DWORD)(ptTrans), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef StormSTransCombineMasks
#define StormSTransCombineMasks(ptTrans1, ptTrans2, nX, nY, dwFlags, pptTrans)                               \
	((BOOL)StormOrdinal443((DWORD)(ptTrans1), (DWORD)(ptTrans2), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwFlags), \
		(DWORD)(pptTrans)))
#endif

#ifndef StormSTransCreateMaskInclusive
#define StormSTransCreateMaskInclusive(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal444((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth),        \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransCreate
#define StormSTransCreate(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans)       \
	((BOOL)StormOrdinal445((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth), \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransCreateMask
#define StormSTransCreateMask(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans)   \
	((BOOL)StormOrdinal446((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth), \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef StormSTransLoad
#define StormSTransLoad(pszName, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal447((DWORD)(pszName), (DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef StormSVidDestroy
#define StormSVidDestroy() \
	((BOOL)StormOrdinal451())
#endif

#ifndef StormSVidGetSize
#define StormSVidGetSize(ptVideo, pdwWidth, pdwHeight, pdwBitDepth) \
	((BOOL)StormOrdinal452((DWORD)(ptVideo), (DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))
#endif

#ifndef StormSVidInitialize
#define StormSVidInitialize(pDirectSound) \
	((BOOL)StormOrdinal453((DWORD)(pDirectSound)))
#endif

#ifndef StormSVidPlayBegin
#define StormSVidPlayBegin(pszName, pvBuffer, prc, ptSize, ptPal, dwFlags, phVideo)            \
	((BOOL)StormOrdinal454((DWORD)(pszName), (DWORD)(pvBuffer), (DWORD)(prc), (DWORD)(ptSize), \
		(DWORD)(ptPal), (DWORD)(dwFlags), (DWORD)(phVideo)))
#endif

#ifndef StormSVidPlayBeginFromMemory
#define StormSVidPlayBeginFromMemory(pbData, dwSize, pvBuffer, prc, ptSize, ptPal, dwFlags, phVideo) \
	((BOOL)StormOrdinal455((DWORD)(pbData), (DWORD)(dwSize), (DWORD)(pvBuffer), (DWORD)(prc),        \
		(DWORD)(ptSize), (DWORD)(ptPal), (DWORD)(dwFlags), (DWORD)(phVideo)))
#endif

#ifndef StormSVidPlayContinueSingle
#define StormSVidPlayContinueSingle(ptVideo, fForce, pfEnd) \
	((BOOL)StormOrdinal457((DWORD)(ptVideo), (DWORD)(fForce), (DWORD)(pfEnd)))
#endif

#ifndef StormSVidPlayEnd
#define StormSVidPlayEnd(ptVideo) \
	((BOOL)StormOrdinal458((DWORD)(ptVideo)))
#endif

#ifndef StormSVidSetVolume
#define StormSVidSetVolume(ptVideo, nVolume, nPan, dwTrack) \
	((BOOL)StormOrdinal459((DWORD)(ptVideo), (DWORD)(nVolume), (DWORD)(nPan), (DWORD)(dwTrack)))
#endif

#ifndef StormSErrDisplayError
#define StormSErrDisplayError(dwErrCode, pszName, nLine, pszText, fAllowContinue, dwExitCode)      \
	((BOOL)StormOrdinal461((DWORD)(dwErrCode), (DWORD)(pszName), (DWORD)(nLine), (DWORD)(pszText), \
		(DWORD)(fAllowContinue), (DWORD)(dwExitCode)))
#endif

#ifndef StormSErrGetErrorStr
#define StormSErrGetErrorStr(dwErrCode, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal462((DWORD)(dwErrCode), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef StormSErrGetLastError
#define StormSErrGetLastError() \
	((DWORD(__stdcall *)(void))StormOrdinal463)()
#endif

#ifndef StormSErrAddMessageSource
#define StormSErrAddMessageSource(wFacility, hModule, dwUnused) \
	((BOOL)StormOrdinal464((DWORD)(wFacility), (DWORD)(hModule), (DWORD)(dwUnused)))
#endif

#ifndef StormSErrSetLastError
#define StormSErrSetLastError(dwError) \
	StormOrdinal465((DWORD)(dwError))
#endif

#ifndef StormSErrReportUnreleasedHandle
#define StormSErrReportUnreleasedHandle(pszName) \
	StormOrdinal467((DWORD)(pszName))
#endif

#ifndef StormSErrSetFatalGuard
#define StormSErrSetFatalGuard(fGuard) \
	StormOrdinal468((DWORD)(fGuard))
#endif

#ifndef StormSErrRegisterHandler
#define StormSErrRegisterHandler(pfnHandler) \
	StormOrdinal469((DWORD)(pfnHandler))
#endif

#ifndef StormSErrUnregisterHandler
#define StormSErrUnregisterHandler(pfnHandler) \
	((DWORD(__stdcall *)(DWORD))StormOrdinal470)((DWORD)(pfnHandler))
#endif

#ifndef StormSCmdGetBool
#define StormSCmdGetBool(dwId) \
	((BOOL)StormOrdinal472((DWORD)(dwId)))
#endif

#ifndef StormSCmdGetNum
#define StormSCmdGetNum(dwId) \
	((DWORD(__stdcall *)(DWORD))StormOrdinal473)((DWORD)(dwId))
#endif

#ifndef StormSCmdProcess
#define StormSCmdProcess(pszCommandLine, fSkipFirst, pfnExtra, pfnError)                    \
	((BOOL)StormOrdinal475((DWORD)(pszCommandLine), (DWORD)(fSkipFirst), (DWORD)(pfnExtra), \
		(DWORD)(pfnError)))
#endif

#ifndef StormSCmdRegisterArgList
#define StormSCmdRegisterArgList(ptArgs, dwCount) \
	((BOOL)StormOrdinal476((DWORD)(ptArgs), (DWORD)(dwCount)))
#endif

#ifndef StormSCmdRegisterArgument
#define StormSCmdRegisterArgument(dwFlags, dwId, pszName, pVariable, dwVariableSize, dwBits, dwMask, \
	pfnCallback)                                                                                     \
	((BOOL)StormOrdinal477((DWORD)(dwFlags), (DWORD)(dwId), (DWORD)(pszName), (DWORD)(pVariable),    \
		(DWORD)(dwVariableSize), (DWORD)(dwBits), (DWORD)(dwMask), (DWORD)(pfnCallback)))
#endif

#ifndef StormSCmdIsArgumentSet
#define StormSCmdIsArgumentSet(dwId) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal478)((DWORD)(dwId)))
#endif

#ifndef StormSCmdProcessCommandLine
#define StormSCmdProcessCommandLine(pfnExtra, pfnError) \
	((BOOL)StormOrdinal479((DWORD)(pfnExtra), (DWORD)(pfnError)))
#endif

#ifndef StormSMemFindNextBlock
#define StormSMemFindNextBlock(dwHeap, pPrev, ppNext, ptInfo) \
	((BOOL)StormOrdinal481((DWORD)(dwHeap), (DWORD)(pPrev), (DWORD)(ppNext), (DWORD)(ptInfo)))
#endif

#ifndef StormSMemFindNextHeap
#define StormSMemFindNextHeap(dwPrev, pdwNext, ptInfo) \
	((BOOL)StormOrdinal482((DWORD)(dwPrev), (DWORD)(pdwNext), (DWORD)(ptInfo)))
#endif

#ifndef StormSMemGetHeapByCaller
#define StormSMemGetHeapByCaller(pszFile, nLine) \
	StormOrdinal483((DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef StormSMemGetHeapByPtr
#define StormSMemGetHeapByPtr(pMemory) \
	StormOrdinal484((DWORD)(pMemory))
#endif

#ifndef StormSMemHeapAlloc
#define StormSMemHeapAlloc(dwHeap, dwFlags, dwBytes) \
	((void *)StormOrdinal485((DWORD)(dwHeap), (DWORD)(dwFlags), (DWORD)(dwBytes)))
#endif

#ifndef StormSMemHeapCreate
#define StormSMemHeapCreate(dwOptions, dwInitialSize, dwMaximumSize) \
	StormOrdinal486((DWORD)(dwOptions), (DWORD)(dwInitialSize), (DWORD)(dwMaximumSize))
#endif

#ifndef StormSMemHeapDestroy
#define StormSMemHeapDestroy(dwHeap) \
	((BOOL)StormOrdinal487((DWORD)(dwHeap)))
#endif

#ifndef StormSMemHeapFree
#define StormSMemHeapFree(dwHeap, dwFlags, pMemory) \
	((BOOL)StormOrdinal488((DWORD)(dwHeap), (DWORD)(dwFlags), (DWORD)(pMemory)))
#endif

#ifndef StormSMemHeapReAlloc
#define StormSMemHeapReAlloc(dwHeap, dwFlags, pMemory, dwBytes) \
	((void *)StormOrdinal489((DWORD)(dwHeap), (DWORD)(dwFlags), (DWORD)(pMemory), (DWORD)(dwBytes)))
#endif

#ifndef StormSMemHeapSize
#define StormSMemHeapSize(dwHeap, dwFlags, pMemory)                                                \
	((DWORD(__stdcall *)(DWORD, DWORD, void *))StormOrdinal490)((DWORD)(dwHeap), (DWORD)(dwFlags), \
		(void *)(pMemory))
#endif

#ifndef StormSMemCopy
#define StormSMemCopy(pDest, pSource, dwBytes) \
	StormOrdinal491((DWORD)(pDest), (DWORD)(pSource), (DWORD)(dwBytes))
#endif

#ifndef StormSMemFill
#define StormSMemFill(pDest, dwBytes, bValue) \
	StormOrdinal492((DWORD)(pDest), (DWORD)(dwBytes), (DWORD)(bValue))
#endif

#ifndef StormSMemMove
#define StormSMemMove(pDest, pSource, dwBytes) \
	((void *)StormOrdinal493((DWORD)(pDest), (DWORD)(pSource), (DWORD)(dwBytes)))
#endif

#ifndef StormSMemZero
#define StormSMemZero(pDest, dwBytes) \
	StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))
#endif

#ifndef StormSMemCmp
#define StormSMemCmp(p1, p2, dwBytes) \
	((int)StormOrdinal495((DWORD)(p1), (DWORD)(p2), (DWORD)(dwBytes)))
#endif

#ifndef StormSMemSetDebugFlags
#define StormSMemSetDebugFlags(dwFlags, bMask) \
	StormOrdinal496((DWORD)(dwFlags), (DWORD)(bMask))
#endif

#ifndef StormSMemDumpState
#define StormSMemDumpState(pfnCallback, pParam) \
	((BOOL)StormOrdinal497((DWORD)(pfnCallback), (DWORD)(pParam)))
#endif

#ifndef StormSStrCopy
#define StormSStrCopy(pszDest, pszSource, dwMaxLength) \
	StormOrdinal501((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))
#endif

#ifndef StormSStrHash
#define StormSStrHash(pszString, dwFlags, dwSeed) \
	StormOrdinal502((DWORD)(pszString), (DWORD)(dwFlags), (DWORD)(dwSeed))
#endif

#ifndef StormSStrAppend
#define StormSStrAppend(pszDest, pszSource, dwMaxLength) \
	StormOrdinal503((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))
#endif

#ifndef StormSStrTokenize
#define StormSStrTokenize(ppszString, pszBuffer, dwBufferChars, pszWhitespace, pfQuoted)                     \
	StormOrdinal504((DWORD)(ppszString), (DWORD)(pszBuffer), (DWORD)(dwBufferChars), (DWORD)(pszWhitespace), \
		(DWORD)(pfQuoted))
#endif

#ifndef StormSStrChrAnyDirection
#define StormSStrChrAnyDirection(pszString, chFind, fReverse) \
	((char *)StormOrdinal505((DWORD)(pszString), (DWORD)(chFind), (DWORD)(fReverse)))
#endif

#ifndef StormSStrLen
#define StormSStrLen(pszString) \
	StormOrdinal506((DWORD)(pszString))
#endif

#ifndef StormSStrDup
#define StormSStrDup(pszString) \
	((char *)StormOrdinal507((DWORD)(pszString)))
#endif

#ifndef StormSStrCmp
#define StormSStrCmp(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal508((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength)))
#endif

#ifndef StormSStrCmpI
#define StormSStrCmpI(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal509((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength)))
#endif

#ifndef StormSMsgBreakHandlerChain
#define StormSMsgBreakHandlerChain(ptParams) \
	((BOOL)StormOrdinal511((DWORD)(ptParams)))
#endif

#ifndef StormSMsgUnregisterCommand
#define StormSMsgUnregisterCommand(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal512((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgUnregisterKeyDown
#define StormSMsgUnregisterKeyDown(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal513((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgUnregisterKeyUp
#define StormSMsgUnregisterKeyUp(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal514((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgUnregisterMessage
#define StormSMsgUnregisterMessage(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal515((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef StormSMsgGetDefWindowProc
#define StormSMsgGetDefWindowProc(dwReserved) \
	StormOrdinal516((DWORD)(dwReserved))
#endif

#ifndef StormSDrawSetWindow
#define StormSDrawSetWindow(hWnd) \
	((BOOL)StormOrdinal517((DWORD)(hWnd)))
#endif

#ifndef StormSDrawGetWindow
#define StormSDrawGetWindow() \
	((HWND)((DWORD(__stdcall *)(void))StormOrdinal518)())
#endif

#ifndef StormSRgnClear
#define StormSRgnClear(hRgn) \
	StormOrdinal521((DWORD)(hRgn))
#endif

#ifndef StormSRgnCombineRect
#define StormSRgnCombineRect(hRgn, prc, dwParam, nMode) \
	StormOrdinal523((DWORD)(hRgn), (DWORD)(prc), (DWORD)(dwParam), (DWORD)(nMode))
#endif

#ifndef StormSRgnCreate
#define StormSRgnCreate(phRgn, dwReserved) \
	StormOrdinal524((DWORD)(phRgn), (DWORD)(dwReserved))
#endif

#ifndef StormSRgnDelete
#define StormSRgnDelete(hRgn) \
	StormOrdinal525((DWORD)(hRgn))
#endif

#ifndef StormSRgnDuplicate
#define StormSRgnDuplicate(hRgn, phNew, dwReserved) \
	StormOrdinal527((DWORD)(hRgn), (DWORD)(phNew), (DWORD)(dwReserved))
#endif

#ifndef StormSRgnGetRectParams
#define StormSRgnGetRectParams(hRgn, prc, pdwCount, pdwParams) \
	StormOrdinal528((DWORD)(hRgn), (DWORD)(prc), (DWORD)(pdwCount), (DWORD)(pdwParams))
#endif

#ifndef StormSRgnGetRects
#define StormSRgnGetRects(hRgn, pdwCount, prcRects) \
	StormOrdinal529((DWORD)(hRgn), (DWORD)(pdwCount), (DWORD)(prcRects))
#endif

#ifndef StormSRgnGetBoundingRect
#define StormSRgnGetBoundingRect(hRgn, prc) \
	StormOrdinal530((DWORD)(hRgn), (DWORD)(prc))
#endif

#ifndef StormSRgnIsPointInRegion
#define StormSRgnIsPointInRegion(hRgn, nX, nY) \
	((BOOL)StormOrdinal531((DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef StormSRgnIsRectInRegion
#define StormSRgnIsRectInRegion(hRgn, prc) \
	((BOOL)StormOrdinal532((DWORD)(hRgn), (DWORD)(prc)))
#endif

#ifndef StormSRgnOffset
#define StormSRgnOffset(hRgn, nX, nY) \
	StormOrdinal533((DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY))
#endif

#ifndef StormSRgnGetRectParamsf
#define StormSRgnGetRectParamsf(hRgn, prc, pdwCount, pdwParams) \
	StormOrdinal535((DWORD)(hRgn), (DWORD)(prc), (DWORD)(pdwCount), (DWORD)(pdwParams))
#endif

#ifndef StormSRgnGetRectsf
#define StormSRgnGetRectsf(hRgn, pdwCount, prcRects) \
	StormOrdinal536((DWORD)(hRgn), (DWORD)(pdwCount), (DWORD)(prcRects))
#endif

#ifndef StormSRgnGetBoundingRectf
#define StormSRgnGetBoundingRectf(hRgn, prc) \
	StormOrdinal537((DWORD)(hRgn), (DWORD)(prc))
#endif

#ifndef StormSRgnIsRectInRegionf
#define StormSRgnIsRectInRegionf(hRgn, prc) \
	((BOOL)StormOrdinal539((DWORD)(hRgn), (DWORD)(prc)))
#endif

#ifndef StormSLogClose
#define StormSLogClose(dwLog) \
	StormOrdinal541((DWORD)(dwLog))
#endif

#ifndef StormSLogCreate
#define StormSLogCreate(pszFile, dwUnused, pdwLog) \
	((BOOL)StormOrdinal542((DWORD)(pszFile), (DWORD)(dwUnused), (DWORD)(pdwLog)))
#endif

#ifndef StormSLogSetTimeStamps
#define StormSLogSetTimeStamps(dwLog, fTime) \
	StormOrdinal543((DWORD)(dwLog), (DWORD)(fTime))
#endif

#ifndef StormSLogDump
#define StormSLogDump(dwLog, pbBuffer, dwBytes) \
	StormOrdinal544((DWORD)(dwLog), (DWORD)(pbBuffer), (DWORD)(dwBytes))
#endif

#ifndef StormSLogFlush
#define StormSLogFlush(dwLog) \
	StormOrdinal545((DWORD)(dwLog))
#endif

#ifndef StormSLogFlushAll
#define StormSLogFlushAll() \
	((DWORD(__stdcall *)(void))StormOrdinal546)()
#endif

#ifndef StormSLogPend
#define StormSLogPend \
	StormOrdinal547
#endif

#ifndef StormSLogSetIndent
#define StormSLogSetIndent(dwLog, nIndent) \
	((int)StormOrdinal549((DWORD)(dwLog), (DWORD)(nIndent)))
#endif

#ifndef StormSLogAddIndent
#define StormSLogAddIndent(dwLog, nDelta) \
	((int)StormOrdinal550((DWORD)(dwLog), (DWORD)(nDelta)))
#endif

#ifndef StormSCompCompress
#define StormSCompCompress(pbDest, pdwDestSize, pbSource, dwSize, dwMethods, nType, nLevel)           \
	((BOOL)StormOrdinal551((DWORD)(pbDest), (DWORD)(pdwDestSize), (DWORD)(pbSource), (DWORD)(dwSize), \
		(DWORD)(dwMethods), (DWORD)(nType), (DWORD)(nLevel)))
#endif

#ifndef StormSCompDecompress
#define StormSCompDecompress(pbDest, pdwDestSize, pbSource, dwSize) \
	((BOOL)StormOrdinal552((DWORD)(pbDest), (DWORD)(pdwDestSize), (DWORD)(pbSource), (DWORD)(dwSize)))
#endif

#ifndef StormSErrDisplayErrorFmt
#define StormSErrDisplayErrorFmt \
	StormOrdinal562
#endif

#ifndef StormSErrIsDisplayingError
#define StormSErrIsDisplayingError() \
	((BOOL)((DWORD(__stdcall *)(void))StormOrdinal563)())
#endif

#ifndef StormSErrSetAssertLocation
#define StormSErrSetAssertLocation(pszFile, nLine) \
	StormOrdinal564((DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef StormSStrChr
#define StormSStrChr(pszString, chFind) \
	((char *)StormOrdinal571((DWORD)(pszString), (DWORD)(chFind)))
#endif

#ifndef StormSStrChrR
#define StormSStrChrR(pszString, chFind) \
	((char *)StormOrdinal572((DWORD)(pszString), (DWORD)(chFind)))
#endif

#ifndef StormSStrToInt
#define StormSStrToInt(pszString) \
	StormOrdinal575((DWORD)(pszString))
#endif

#ifndef StormSStrToUnsigned
#define StormSStrToUnsigned(pszString) \
	StormOrdinal576((DWORD)(pszString))
#endif

#ifndef StormSStrPrintf
#define StormSStrPrintf \
	StormOrdinal578
#endif

#ifndef StormSBigAdd
#define StormSBigAdd(ptDest, ptA, ptB) \
	StormOrdinal601((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigAnd
#define StormSBigAnd(ptDest, ptA, ptB) \
	StormOrdinal602((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigCompare
#define StormSBigCompare(ptA, ptB) \
	((int)StormOrdinal603((DWORD)(ptA), (DWORD)(ptB)))
#endif

#ifndef StormSBigCopy
#define StormSBigCopy(ptDest, ptSource) \
	StormOrdinal604((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef StormSBigDec
#define StormSBigDec(ptDest, ptSource) \
	StormOrdinal605((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef StormSBigDel
#define StormSBigDel(ptBig) \
	StormOrdinal606((DWORD)(ptBig))
#endif

#ifndef StormSBigDiv
#define StormSBigDiv(ptQuot, ptA, ptB) \
	StormOrdinal607((DWORD)(ptQuot), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigFindPrime
#define StormSBigFindPrime(ptDest, dwBits, ptSeed, ptExponent) \
	StormOrdinal608((DWORD)(ptDest), (DWORD)(dwBits), (DWORD)(ptSeed), (DWORD)(ptExponent))
#endif

#ifndef StormSBigFromBinary
#define StormSBigFromBinary(ptBig, pbData, dwBytes) \
	StormOrdinal609((DWORD)(ptBig), (DWORD)(pbData), (DWORD)(dwBytes))
#endif

#ifndef StormSBigFromStr
#define StormSBigFromStr(ptBig, pszString) \
	StormOrdinal610((DWORD)(ptBig), (DWORD)(pszString))
#endif

#ifndef StormSBigFromStuffed
#define StormSBigFromStuffed(ptBig, pbData, dwBytes, pdwUsed) \
	StormOrdinal611((DWORD)(ptBig), (DWORD)(pbData), (DWORD)(dwBytes), (DWORD)(pdwUsed))
#endif

#ifndef StormSBigFromUnsigned
#define StormSBigFromUnsigned(ptBig, dwValue) \
	StormOrdinal612((DWORD)(ptBig), (DWORD)(dwValue))
#endif

#ifndef StormSBigGcd
#define StormSBigGcd(ptDest, ptA, ptB) \
	StormOrdinal613((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigInc
#define StormSBigInc(ptDest, ptSource) \
	StormOrdinal614((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef StormSBigInvMod
#define StormSBigInvMod(ptDest, ptA, ptMod) \
	StormOrdinal615((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptMod))
#endif

#ifndef StormSBigIsEven
#define StormSBigIsEven(ptBig) \
	((BOOL)StormOrdinal616((DWORD)(ptBig)))
#endif

#ifndef StormSBigIsOdd
#define StormSBigIsOdd(ptBig) \
	((BOOL)StormOrdinal617((DWORD)(ptBig)))
#endif

#ifndef StormSBigIsOne
#define StormSBigIsOne(ptBig) \
	((BOOL)StormOrdinal618((DWORD)(ptBig)))
#endif

#ifndef StormSBigIsPrime
#define StormSBigIsPrime(ptBig) \
	((BOOL)StormOrdinal619((DWORD)(ptBig)))
#endif

#ifndef StormSBigIsZero
#define StormSBigIsZero(ptBig) \
	((BOOL)StormOrdinal620((DWORD)(ptBig)))
#endif

#ifndef StormSBigMod
#define StormSBigMod(ptRem, ptA, ptB) \
	StormOrdinal621((DWORD)(ptRem), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigMul
#define StormSBigMul(ptDest, ptA, ptB) \
	StormOrdinal622((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigMulMod
#define StormSBigMulMod(ptDest, ptA, ptB, ptMod) \
	StormOrdinal623((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB), (DWORD)(ptMod))
#endif

#ifndef StormSBigNew
#define StormSBigNew(pptBig) \
	StormOrdinal624((DWORD)(pptBig))
#endif

#ifndef StormSBigNot
#define StormSBigNot(ptDest, ptSource) \
	StormOrdinal625((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef StormSBigOr
#define StormSBigOr(ptDest, ptA, ptB) \
	StormOrdinal626((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigPow
#define StormSBigPow(ptDest, ptBase, dwExponent) \
	StormOrdinal627((DWORD)(ptDest), (DWORD)(ptBase), (DWORD)(dwExponent))
#endif

#ifndef StormSBigPowMod
#define StormSBigPowMod(ptDest, ptBase, ptExponent, ptMod) \
	StormOrdinal628((DWORD)(ptDest), (DWORD)(ptBase), (DWORD)(ptExponent), (DWORD)(ptMod))
#endif

#ifndef StormSBigRand
#define StormSBigRand(ptDest, ptMod, ptState) \
	StormOrdinal629((DWORD)(ptDest), (DWORD)(ptMod), (DWORD)(ptState))
#endif

#ifndef StormSBigSetPowerOfTwo
#define StormSBigSetPowerOfTwo(ptBig, dwBit) \
	StormOrdinal630((DWORD)(ptBig), (DWORD)(dwBit))
#endif

#ifndef StormSBigSetOne
#define StormSBigSetOne(ptBig) \
	StormOrdinal631((DWORD)(ptBig))
#endif

#ifndef StormSBigSetZero
#define StormSBigSetZero(ptBig) \
	StormOrdinal632((DWORD)(ptBig))
#endif

#ifndef StormSBigShl
#define StormSBigShl(ptDest, ptSource, dwBits) \
	StormOrdinal633((DWORD)(ptDest), (DWORD)(ptSource), (DWORD)(dwBits))
#endif

#ifndef StormSBigShr
#define StormSBigShr(ptDest, ptSource, dwBits) \
	StormOrdinal634((DWORD)(ptDest), (DWORD)(ptSource), (DWORD)(dwBits))
#endif

#ifndef StormSBigSquare
#define StormSBigSquare(ptDest, ptA) \
	StormOrdinal635((DWORD)(ptDest), (DWORD)(ptA))
#endif

#ifndef StormSBigSubtract
#define StormSBigSubtract(ptDest, ptA, ptB) \
	StormOrdinal636((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSBigToBinaryArray
#define StormSBigToBinaryArray(ptBig, ptOut, fAppend) \
	StormOrdinal637((DWORD)(ptBig), (DWORD)(ptOut), (DWORD)(fAppend))
#endif

#ifndef StormSBigToBinaryBuffer
#define StormSBigToBinaryBuffer(ptBig, pbOut, dwMax, pdwBytes) \
	StormOrdinal638((DWORD)(ptBig), (DWORD)(pbOut), (DWORD)(dwMax), (DWORD)(pdwBytes))
#endif

#ifndef StormSBigToBinaryPtr
#define StormSBigToBinaryPtr(ptBig, ppbData, pdwBytes) \
	StormOrdinal639((DWORD)(ptBig), (DWORD)(ppbData), (DWORD)(pdwBytes))
#endif

#ifndef StormSBigToStrArray
#define StormSBigToStrArray(ptBig, ptOut, fAppend) \
	StormOrdinal640((DWORD)(ptBig), (DWORD)(ptOut), (DWORD)(fAppend))
#endif

#ifndef StormSBigToStrBuffer
#define StormSBigToStrBuffer(ptBig, pszOut, dwMax) \
	StormOrdinal641((DWORD)(ptBig), (DWORD)(pszOut), (DWORD)(dwMax))
#endif

#ifndef StormSBigToStrPtr
#define StormSBigToStrPtr(ptBig, ppszOut) \
	StormOrdinal642((DWORD)(ptBig), (DWORD)(ppszOut))
#endif

#ifndef StormSBigToStuffedArray
#define StormSBigToStuffedArray(ptBig, ptOut, fAppend) \
	StormOrdinal643((DWORD)(ptBig), (DWORD)(ptOut), (DWORD)(fAppend))
#endif

#ifndef StormSBigToStuffedBuffer
#define StormSBigToStuffedBuffer(ptBig, pbOut, dwMax, pdwBytes) \
	StormOrdinal644((DWORD)(ptBig), (DWORD)(pbOut), (DWORD)(dwMax), (DWORD)(pdwBytes))
#endif

#ifndef StormSBigToStuffedPtr
#define StormSBigToStuffedPtr(ptBig, ppbData, pdwBytes) \
	StormOrdinal645((DWORD)(ptBig), (DWORD)(ppbData), (DWORD)(pdwBytes))
#endif

#ifndef StormSBigToUnsigned
#define StormSBigToUnsigned(ptBig, pdwValue) \
	StormOrdinal646((DWORD)(ptBig), (DWORD)(pdwValue))
#endif

#ifndef StormSBigXor
#define StormSBigXor(ptDest, ptA, ptB) \
	StormOrdinal647((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef StormSNetCreateGameRaw
#define StormSNetCreateGameRaw StormOrdinal101
#endif
#ifndef StormSNetDestroyRaw
#define StormSNetDestroyRaw StormOrdinal102
#endif
#ifndef StormSNetEnumDevicesRaw
#define StormSNetEnumDevicesRaw StormOrdinal103_ThisCall
#endif
#ifndef StormSNetEnumGamesRaw
#define StormSNetEnumGamesRaw StormOrdinal104_ThisCall
#endif
#ifndef StormSNetEnumProvidersRaw
#define StormSNetEnumProvidersRaw StormOrdinal105
#endif
#ifndef StormSNetDropPlayerRaw
#define StormSNetDropPlayerRaw StormOrdinal106
#endif
#ifndef StormSNetGetGameInfoRaw
#define StormSNetGetGameInfoRaw StormOrdinal107
#endif
#ifndef StormSNetGetNetworkLatencyRaw
#define StormSNetGetNetworkLatencyRaw StormOrdinal108
#endif
#ifndef StormSNetGetNumPlayersRaw
#define StormSNetGetNumPlayersRaw StormOrdinal109
#endif
#ifndef StormSNetGetOwnerTurnsWaitingRaw
#define StormSNetGetOwnerTurnsWaitingRaw StormOrdinal110
#endif
#ifndef StormSNetGetPerformanceDataRaw
#define StormSNetGetPerformanceDataRaw StormOrdinal111
#endif
#ifndef StormSNetGetPlayerCapsRaw
#define StormSNetGetPlayerCapsRaw StormOrdinal112
#endif
#ifndef StormSNetGetPlayerNameRaw
#define StormSNetGetPlayerNameRaw StormOrdinal113
#endif
#ifndef StormSNetGetProviderCapsRaw
#define StormSNetGetProviderCapsRaw StormOrdinal114
#endif
#ifndef StormSNetGetTurnsInTransitRaw
#define StormSNetGetTurnsInTransitRaw StormOrdinal115
#endif
#ifndef StormSNetInitializeDeviceRaw
#define StormSNetInitializeDeviceRaw StormOrdinal116
#endif
#ifndef StormSNetInitializeProviderRaw
#define StormSNetInitializeProviderRaw StormOrdinal117
#endif
#ifndef StormSNetJoinGameRaw
#define StormSNetJoinGameRaw StormOrdinal118
#endif
#ifndef StormSNetLeaveGameRaw
#define StormSNetLeaveGameRaw StormOrdinal119
#endif
#ifndef StormSNetPerformUpgradeRaw
#define StormSNetPerformUpgradeRaw StormOrdinal120
#endif
#ifndef StormSNetReceiveMessageRaw
#define StormSNetReceiveMessageRaw StormOrdinal121
#endif
#ifndef StormSNetReceiveTurnsRaw
#define StormSNetReceiveTurnsRaw StormOrdinal122
#endif
#ifndef StormSNetRegisterEventHandlerRaw
#define StormSNetRegisterEventHandlerRaw StormOrdinal123
#endif
#ifndef StormSNetResetLatencyMeasurementsRaw
#define StormSNetResetLatencyMeasurementsRaw StormOrdinal124
#endif
#ifndef StormSNetSelectGameRaw
#define StormSNetSelectGameRaw StormOrdinal125
#endif
#ifndef StormSNetSelectProviderRaw
#define StormSNetSelectProviderRaw StormOrdinal126
#endif
#ifndef StormSNetSendMessageRaw
#define StormSNetSendMessageRaw StormOrdinal127
#endif
#ifndef StormSNetSendTurnRaw
#define StormSNetSendTurnRaw StormOrdinal128
#endif
#ifndef StormSNetSetBasePlayerRaw
#define StormSNetSetBasePlayerRaw StormOrdinal129
#endif
#ifndef StormSNetSetGameModeRaw
#define StormSNetSetGameModeRaw StormOrdinal130
#endif
#ifndef StormSNetUnregisterEventHandlerRaw
#define StormSNetUnregisterEventHandlerRaw StormOrdinal131
#endif
#ifndef StormSNetEnumGamesExRaw
#define StormSNetEnumGamesExRaw StormOrdinal133
#endif
#ifndef StormSNetSetServerChatCommandRaw
#define StormSNetSetServerChatCommandRaw StormOrdinal134
#endif
#ifndef StormSNetSendDatagramRaw
#define StormSNetSendDatagramRaw StormOrdinal135
#endif
#ifndef StormSNetReceiveDatagramRaw
#define StormSNetReceiveDatagramRaw StormOrdinal136
#endif
#ifndef StormSNetDisconnectAllRaw
#define StormSNetDisconnectAllRaw StormOrdinal137
#endif
#ifndef StormSNetCreateLadderGameRaw
#define StormSNetCreateLadderGameRaw StormOrdinal138
#endif
#ifndef StormSNetReportGameResultRaw
#define StormSNetReportGameResultRaw StormOrdinal139
#endif
#ifndef StormSNetCheckDataFileRaw
#define StormSNetCheckDataFileRaw StormOrdinal140
#endif
#ifndef StormSDlgBeginPaintRaw
#define StormSDlgBeginPaintRaw StormOrdinal201
#endif
#ifndef StormSDlgBltToWindowInclusiveRaw
#define StormSDlgBltToWindowInclusiveRaw StormOrdinal202
#endif
#ifndef StormSDlgCheckTimersRaw
#define StormSDlgCheckTimersRaw StormOrdinal203
#endif
#ifndef StormSDlgCreateDialogIndirectParamRaw
#define StormSDlgCreateDialogIndirectParamRaw StormOrdinal204
#endif
#ifndef StormSDlgCreateDialogParamRaw
#define StormSDlgCreateDialogParamRaw StormOrdinal205
#endif
#ifndef StormSDlgDefDialogProcRaw
#define StormSDlgDefDialogProcRaw StormOrdinal206
#endif
#ifndef StormSDlgDialogBoxIndirectParamRaw
#define StormSDlgDialogBoxIndirectParamRaw StormOrdinal208
#endif
#ifndef StormSDlgDialogBoxParamRaw
#define StormSDlgDialogBoxParamRaw StormOrdinal209
#endif
#ifndef StormSDlgDrawBitmapRaw
#define StormSDlgDrawBitmapRaw StormOrdinal210
#endif
#ifndef StormSDlgEndDialogRaw
#define StormSDlgEndDialogRaw StormOrdinal211
#endif
#ifndef StormSDlgEndPaintRaw
#define StormSDlgEndPaintRaw StormOrdinal212
#endif
#ifndef StormSDlgKillTimerRaw
#define StormSDlgKillTimerRaw StormOrdinal213
#endif
#ifndef StormSDlgSetBaseFontRaw
#define StormSDlgSetBaseFontRaw StormOrdinal214
#endif
#ifndef StormSDlgSetBitmapInclusiveRaw
#define StormSDlgSetBitmapInclusiveRaw StormOrdinal215
#endif
#ifndef StormSDlgSetControlBitmapsRaw
#define StormSDlgSetControlBitmapsRaw StormOrdinal216
#endif
#ifndef StormSDlgSetSystemCursorRaw
#define StormSDlgSetSystemCursorRaw StormOrdinal217
#endif
#ifndef StormSDlgSetCursorRaw
#define StormSDlgSetCursorRaw StormOrdinal218
#endif
#ifndef StormSDlgSetTimerRaw
#define StormSDlgSetTimerRaw StormOrdinal219
#endif
#ifndef StormSDlgUpdateCursorRaw
#define StormSDlgUpdateCursorRaw StormOrdinal220
#endif
#ifndef StormSDlgBltToWindowRaw
#define StormSDlgBltToWindowRaw StormOrdinal221
#endif
#ifndef StormSDlgSetBitmapRaw
#define StormSDlgSetBitmapRaw StormOrdinal222
#endif
#ifndef StormSDlgSetLocaleRaw
#define StormSDlgSetLocaleRaw StormOrdinal223
#endif
#ifndef StormSFileAuthenticateArchiveRaw
#define StormSFileAuthenticateArchiveRaw StormOrdinal251
#endif
#ifndef StormSFileCloseArchiveRaw
#define StormSFileCloseArchiveRaw StormOrdinal252_ThisCall
#endif
#ifndef StormSFileCloseFileRaw
#define StormSFileCloseFileRaw StormOrdinal253_ThisCall
#endif
#ifndef StormSFileDdaBeginRaw
#define StormSFileDdaBeginRaw StormOrdinal254
#endif
#ifndef StormSFileDdaBeginExRaw
#define StormSFileDdaBeginExRaw StormOrdinal255
#endif
#ifndef StormSFileDdaDestroyRaw
#define StormSFileDdaDestroyRaw StormOrdinal256
#endif
#ifndef StormSFileDdaEndRaw
#define StormSFileDdaEndRaw StormOrdinal257_ThisCall
#endif
#ifndef StormSFileDdaGetPosRaw
#define StormSFileDdaGetPosRaw StormOrdinal258
#endif
#ifndef StormSFileDdaGetVolumeRaw
#define StormSFileDdaGetVolumeRaw StormOrdinal259
#endif
#ifndef StormSFileDdaInitializeRaw
#define StormSFileDdaInitializeRaw StormOrdinal260
#endif
#ifndef StormSFileDdaSetVolumeRaw
#define StormSFileDdaSetVolumeRaw StormOrdinal261_ThisCall
#endif
#ifndef StormSFileDestroyRaw
#define StormSFileDestroyRaw StormOrdinal262
#endif
#ifndef StormSFileEnableDirectAccessRaw
#define StormSFileEnableDirectAccessRaw StormOrdinal263
#endif
#ifndef StormSFileGetFileArchiveRaw
#define StormSFileGetFileArchiveRaw StormOrdinal264
#endif
#ifndef StormSFileGetFileSizeRaw
#define StormSFileGetFileSizeRaw StormOrdinal265
#endif
#ifndef StormSFileOpenArchiveRaw
#define StormSFileOpenArchiveRaw StormOrdinal266
#endif
#ifndef StormSFileOpenFileRaw
#define StormSFileOpenFileRaw StormOrdinal267
#endif
#ifndef StormSFileOpenFileExRaw
#define StormSFileOpenFileExRaw StormOrdinal268
#endif
#ifndef StormSFileReadFileRaw
#define StormSFileReadFileRaw StormOrdinal269
#endif
#ifndef StormSFileSetBasePathRaw
#define StormSFileSetBasePathRaw StormOrdinal270
#endif
#ifndef StormSFileSetFilePointerRaw
#define StormSFileSetFilePointerRaw StormOrdinal271
#endif
#ifndef StormSFileSetLocaleRaw
#define StormSFileSetLocaleRaw StormOrdinal272
#endif
#ifndef StormSFileGetBasePathRaw
#define StormSFileGetBasePathRaw StormOrdinal273
#endif
#ifndef StormSFileSetIoErrorModeRaw
#define StormSFileSetIoErrorModeRaw StormOrdinal274
#endif
#ifndef StormSFileGetArchiveNameRaw
#define StormSFileGetArchiveNameRaw StormOrdinal275
#endif
#ifndef StormSFileGetFileNameRaw
#define StormSFileGetFileNameRaw StormOrdinal276
#endif
#ifndef StormSFileGetArchiveInfoRaw
#define StormSFileGetArchiveInfoRaw StormOrdinal277
#endif
#ifndef StormSFileSetPlatformRaw
#define StormSFileSetPlatformRaw StormOrdinal278
#endif
#ifndef StormSFileLoadFileRaw
#define StormSFileLoadFileRaw StormOrdinal279
#endif
#ifndef StormSFileUnloadFileRaw
#define StormSFileUnloadFileRaw StormOrdinal280
#endif
#ifndef StormSFileLoadFileFromRaw
#define StormSFileLoadFileFromRaw StormOrdinal281
#endif
#ifndef StormSFilePrioritizeRequestRaw
#define StormSFilePrioritizeRequestRaw StormOrdinal282
#endif
#ifndef StormSFileCancelRequestRaw
#define StormSFileCancelRequestRaw StormOrdinal283
#endif
#ifndef StormSFileSetAsyncRateRaw
#define StormSFileSetAsyncRateRaw StormOrdinal284
#endif
#ifndef StormSFileSetDataChunkSizeRaw
#define StormSFileSetDataChunkSizeRaw StormOrdinal285
#endif
#ifndef StormSFileEnableSeekOptimizationRaw
#define StormSFileEnableSeekOptimizationRaw StormOrdinal286
#endif
#ifndef StormSFileReadFileExRaw
#define StormSFileReadFileExRaw StormOrdinal287
#endif
#ifndef StormSFileCancelRequestExRaw
#define StormSFileCancelRequestExRaw StormOrdinal288
#endif
#ifndef StormDestroyRaw
#define StormDestroyRaw StormOrdinal301
#endif
#ifndef StormGetInstanceRaw
#define StormGetInstanceRaw StormOrdinal302
#endif
#ifndef StormGetOptionRaw
#define StormGetOptionRaw StormOrdinal303
#endif
#ifndef StormSetOptionRaw
#define StormSetOptionRaw StormOrdinal304
#endif
#ifndef StormSBltROP3PatternRaw
#define StormSBltROP3PatternRaw StormOrdinal312
#endif
#ifndef StormSBltROP3BlockRaw
#define StormSBltROP3BlockRaw StormOrdinal313
#endif
#ifndef StormSBltROP3ClippedRaw
#define StormSBltROP3ClippedRaw StormOrdinal314
#endif
#ifndef StormSBltROP3TiledRaw
#define StormSBltROP3TiledRaw StormOrdinal315
#endif
#ifndef StormSBmpDecodeImageRaw
#define StormSBmpDecodeImageRaw StormOrdinal321
#endif
#ifndef StormSBmpLoadImageRaw
#define StormSBmpLoadImageRaw StormOrdinal323
#endif
#ifndef StormSBmpSaveImageRaw
#define StormSBmpSaveImageRaw StormOrdinal324
#endif
#ifndef StormSBmpAllocLoadImageRaw
#define StormSBmpAllocLoadImageRaw StormOrdinal325
#endif
#ifndef StormSBmpSaveImageStrideRaw
#define StormSBmpSaveImageStrideRaw StormOrdinal326
#endif
#ifndef StormSCodeCompileRaw
#define StormSCodeCompileRaw StormOrdinal331
#endif
#ifndef StormSCodeDeleteRaw
#define StormSCodeDeleteRaw StormOrdinal332
#endif
#ifndef StormSCodeExecuteRaw
#define StormSCodeExecuteRaw StormOrdinal334
#endif
#ifndef StormSCodeGetListingRaw
#define StormSCodeGetListingRaw StormOrdinal335
#endif
#ifndef StormSDrawInitializeRaw
#define StormSDrawInitializeRaw StormOrdinal341
#endif
#ifndef StormSDrawCaptureScreenRaw
#define StormSDrawCaptureScreenRaw StormOrdinal342
#endif
#ifndef StormSDrawClearSurfaceRaw
#define StormSDrawClearSurfaceRaw StormOrdinal343
#endif
#ifndef StormSDrawDestroyRaw
#define StormSDrawDestroyRaw StormOrdinal344
#endif
#ifndef StormSDrawFlipPageRaw
#define StormSDrawFlipPageRaw StormOrdinal345
#endif
#ifndef StormSDrawGetFrameWindowRaw
#define StormSDrawGetFrameWindowRaw StormOrdinal346
#endif
#ifndef StormSDrawGetObjectsRaw
#define StormSDrawGetObjectsRaw StormOrdinal347
#endif
#ifndef StormSDrawGetScreenSizeRaw
#define StormSDrawGetScreenSizeRaw StormOrdinal348
#endif
#ifndef StormSDrawGetServiceLevelRaw
#define StormSDrawGetServiceLevelRaw StormOrdinal349
#endif
#ifndef StormSDrawLockSurfaceRaw
#define StormSDrawLockSurfaceRaw StormOrdinal350
#endif
#ifndef StormSDrawManualInitializeRaw
#define StormSDrawManualInitializeRaw StormOrdinal351
#endif
#ifndef StormSDrawMessageBoxRaw
#define StormSDrawMessageBoxRaw StormOrdinal352
#endif
#ifndef StormSDrawPostCloseRaw
#define StormSDrawPostCloseRaw StormOrdinal353
#endif
#ifndef StormSDrawRealizePaletteRaw
#define StormSDrawRealizePaletteRaw StormOrdinal354
#endif
#ifndef StormSDrawSelectGdiSurfaceRaw
#define StormSDrawSelectGdiSurfaceRaw StormOrdinal355_ThisCall
#endif
#ifndef StormSDrawUnlockSurfaceRaw
#define StormSDrawUnlockSurfaceRaw StormOrdinal356
#endif
#ifndef StormSDrawUpdatePaletteRaw
#define StormSDrawUpdatePaletteRaw StormOrdinal357
#endif
#ifndef StormSDrawUpdateScreenRaw
#define StormSDrawUpdateScreenRaw StormOrdinal358
#endif
#ifndef StormSDrawWaitVerticalBlankRaw
#define StormSDrawWaitVerticalBlankRaw StormOrdinal359
#endif
#ifndef StormSEvtDispatchRaw
#define StormSEvtDispatchRaw StormOrdinal372
#endif
#ifndef StormSEvtRegisterHandlerRaw
#define StormSEvtRegisterHandlerRaw StormOrdinal373
#endif
#ifndef StormSEvtUnregisterHandlerRaw
#define StormSEvtUnregisterHandlerRaw StormOrdinal374
#endif
#ifndef StormSEvtUnregisterTypeRaw
#define StormSEvtUnregisterTypeRaw StormOrdinal375
#endif
#ifndef StormSEvtPopStateRaw
#define StormSEvtPopStateRaw StormOrdinal376
#endif
#ifndef StormSEvtPushStateRaw
#define StormSEvtPushStateRaw StormOrdinal377
#endif
#ifndef StormSEvtBreakHandlerChainRaw
#define StormSEvtBreakHandlerChainRaw StormOrdinal378
#endif
#ifndef StormSGdiBitBltRaw
#define StormSGdiBitBltRaw StormOrdinal381
#endif
#ifndef StormSGdiCreateFontRaw
#define StormSGdiCreateFontRaw StormOrdinal382
#endif
#ifndef StormSGdiDeleteObjectRaw
#define StormSGdiDeleteObjectRaw StormOrdinal383
#endif
#ifndef StormSGdiExtTextOutRaw
#define StormSGdiExtTextOutRaw StormOrdinal385
#endif
#ifndef StormSGdiImportFontRaw
#define StormSGdiImportFontRaw StormOrdinal386
#endif
#ifndef StormSGdiLoadFontRaw
#define StormSGdiLoadFontRaw StormOrdinal387
#endif
#ifndef StormSGdiRectangleRaw
#define StormSGdiRectangleRaw StormOrdinal388
#endif
#ifndef StormSGdiSelectObjectRaw
#define StormSGdiSelectObjectRaw StormOrdinal389
#endif
#ifndef StormSGdiSetPitchRaw
#define StormSGdiSetPitchRaw StormOrdinal390
#endif
#ifndef StormSGdiTextOutRaw
#define StormSGdiTextOutRaw StormOrdinal391
#endif
#ifndef StormSGdiSetTargetDimensionsRaw
#define StormSGdiSetTargetDimensionsRaw StormOrdinal392
#endif
#ifndef StormSGdiGetTextExtentRaw
#define StormSGdiGetTextExtentRaw StormOrdinal393
#endif
#ifndef StormSMemAllocRaw
#define StormSMemAllocRaw StormOrdinal401
#endif
#ifndef StormSMemFreeRaw
#define StormSMemFreeRaw StormOrdinal403
#endif
#ifndef StormSMemGetSizeRaw
#define StormSMemGetSizeRaw StormOrdinal404
#endif
#ifndef StormSMemReAllocRaw
#define StormSMemReAllocRaw StormOrdinal405
#endif
#ifndef StormSMsgDispatchMessageRaw
#define StormSMsgDispatchMessageRaw StormOrdinal412
#endif
#ifndef StormSMsgRunMessageLoopRaw
#define StormSMsgRunMessageLoopRaw StormOrdinal413
#endif
#ifndef StormSMsgRegisterCommandRaw
#define StormSMsgRegisterCommandRaw StormOrdinal414
#endif
#ifndef StormSMsgRegisterKeyDownRaw
#define StormSMsgRegisterKeyDownRaw StormOrdinal415
#endif
#ifndef StormSMsgRegisterKeyUpRaw
#define StormSMsgRegisterKeyUpRaw StormOrdinal416
#endif
#ifndef StormSMsgRegisterMessageRaw
#define StormSMsgRegisterMessageRaw StormOrdinal417
#endif
#ifndef StormSMsgPopRegisterStateRaw
#define StormSMsgPopRegisterStateRaw StormOrdinal418
#endif
#ifndef StormSMsgPushRegisterStateRaw
#define StormSMsgPushRegisterStateRaw StormOrdinal419
#endif
#ifndef StormSRegLoadDataRaw
#define StormSRegLoadDataRaw StormOrdinal421
#endif
#ifndef StormSRegLoadStringRaw
#define StormSRegLoadStringRaw StormOrdinal422
#endif
#ifndef StormSRegLoadValueRaw
#define StormSRegLoadValueRaw StormOrdinal423
#endif
#ifndef StormSRegSaveDataRaw
#define StormSRegSaveDataRaw StormOrdinal424
#endif
#ifndef StormSRegSaveStringRaw
#define StormSRegSaveStringRaw StormOrdinal425
#endif
#ifndef StormSRegSaveValueRaw
#define StormSRegSaveValueRaw StormOrdinal426
#endif
#ifndef StormSRegGetBaseKeyRaw
#define StormSRegGetBaseKeyRaw StormOrdinal427
#endif
#ifndef StormSRegDeleteValueRaw
#define StormSRegDeleteValueRaw StormOrdinal428
#endif
#ifndef StormSTransBltRaw
#define StormSTransBltRaw StormOrdinal431
#endif
#ifndef StormSTransBltUsingRunsRaw
#define StormSTransBltUsingRunsRaw StormOrdinal432
#endif
#ifndef StormSTransCreateInclusiveRaw
#define StormSTransCreateInclusiveRaw StormOrdinal433
#endif
#ifndef StormSTransDeleteRaw
#define StormSTransDeleteRaw StormOrdinal434
#endif
#ifndef StormSTransDuplicateRaw
#define StormSTransDuplicateRaw StormOrdinal436
#endif
#ifndef StormSTransIntersectDirtyArrayRaw
#define StormSTransIntersectDirtyArrayRaw StormOrdinal437
#endif
#ifndef StormSTransInvertMaskRaw
#define StormSTransInvertMaskRaw StormOrdinal438
#endif
#ifndef StormSTransLoadInclusiveRaw
#define StormSTransLoadInclusiveRaw StormOrdinal439
#endif
#ifndef StormSTransSetDirtyArrayInfoRaw
#define StormSTransSetDirtyArrayInfoRaw StormOrdinal440
#endif
#ifndef StormSTransUpdateDirtyArrayRaw
#define StormSTransUpdateDirtyArrayRaw StormOrdinal441
#endif
#ifndef StormSTransIsPixelInMaskRaw
#define StormSTransIsPixelInMaskRaw StormOrdinal442
#endif
#ifndef StormSTransCombineMasksRaw
#define StormSTransCombineMasksRaw StormOrdinal443
#endif
#ifndef StormSTransCreateMaskInclusiveRaw
#define StormSTransCreateMaskInclusiveRaw StormOrdinal444
#endif
#ifndef StormSTransCreateRaw
#define StormSTransCreateRaw StormOrdinal445
#endif
#ifndef StormSTransCreateMaskRaw
#define StormSTransCreateMaskRaw StormOrdinal446
#endif
#ifndef StormSTransLoadRaw
#define StormSTransLoadRaw StormOrdinal447
#endif
#ifndef StormSVidDestroyRaw
#define StormSVidDestroyRaw StormOrdinal451
#endif
#ifndef StormSVidGetSizeRaw
#define StormSVidGetSizeRaw StormOrdinal452
#endif
#ifndef StormSVidInitializeRaw
#define StormSVidInitializeRaw StormOrdinal453
#endif
#ifndef StormSVidPlayBeginRaw
#define StormSVidPlayBeginRaw StormOrdinal454
#endif
#ifndef StormSVidPlayBeginFromMemoryRaw
#define StormSVidPlayBeginFromMemoryRaw StormOrdinal455
#endif
#ifndef StormSVidPlayContinueRaw
#define StormSVidPlayContinueRaw StormOrdinal456
#endif
#ifndef StormSVidPlayContinueSingleRaw
#define StormSVidPlayContinueSingleRaw StormOrdinal457
#endif
#ifndef StormSVidPlayEndRaw
#define StormSVidPlayEndRaw StormOrdinal458
#endif
#ifndef StormSVidSetVolumeRaw
#define StormSVidSetVolumeRaw StormOrdinal459
#endif
#ifndef StormSErrDisplayErrorRaw
#define StormSErrDisplayErrorRaw StormOrdinal461
#endif
#ifndef StormSErrGetErrorStrRaw
#define StormSErrGetErrorStrRaw StormOrdinal462
#endif
#ifndef StormSErrGetLastErrorRaw
#define StormSErrGetLastErrorRaw StormOrdinal463
#endif
#ifndef StormSErrAddMessageSourceRaw
#define StormSErrAddMessageSourceRaw StormOrdinal464
#endif
#ifndef StormSErrSetLastErrorRaw
#define StormSErrSetLastErrorRaw StormOrdinal465
#endif
#ifndef StormSErrReportUnreleasedHandleRaw
#define StormSErrReportUnreleasedHandleRaw StormOrdinal467
#endif
#ifndef StormSErrSetFatalGuardRaw
#define StormSErrSetFatalGuardRaw StormOrdinal468
#endif
#ifndef StormSErrRegisterHandlerRaw
#define StormSErrRegisterHandlerRaw StormOrdinal469
#endif
#ifndef StormSErrUnregisterHandlerRaw
#define StormSErrUnregisterHandlerRaw StormOrdinal470
#endif
#ifndef StormSCmdGetBoolRaw
#define StormSCmdGetBoolRaw StormOrdinal472
#endif
#ifndef StormSCmdGetNumRaw
#define StormSCmdGetNumRaw StormOrdinal473
#endif
#ifndef StormSCmdGetStringRaw
#define StormSCmdGetStringRaw StormOrdinal474
#endif
#ifndef StormSCmdProcessRaw
#define StormSCmdProcessRaw StormOrdinal475
#endif
#ifndef StormSCmdRegisterArgListRaw
#define StormSCmdRegisterArgListRaw StormOrdinal476
#endif
#ifndef StormSCmdRegisterArgumentRaw
#define StormSCmdRegisterArgumentRaw StormOrdinal477
#endif
#ifndef StormSCmdIsArgumentSetRaw
#define StormSCmdIsArgumentSetRaw StormOrdinal478
#endif
#ifndef StormSCmdProcessCommandLineRaw
#define StormSCmdProcessCommandLineRaw StormOrdinal479
#endif
#ifndef StormSMemFindNextBlockRaw
#define StormSMemFindNextBlockRaw StormOrdinal481
#endif
#ifndef StormSMemFindNextHeapRaw
#define StormSMemFindNextHeapRaw StormOrdinal482
#endif
#ifndef StormSMemGetHeapByCallerRaw
#define StormSMemGetHeapByCallerRaw StormOrdinal483
#endif
#ifndef StormSMemGetHeapByPtrRaw
#define StormSMemGetHeapByPtrRaw StormOrdinal484
#endif
#ifndef StormSMemHeapAllocRaw
#define StormSMemHeapAllocRaw StormOrdinal485
#endif
#ifndef StormSMemHeapCreateRaw
#define StormSMemHeapCreateRaw StormOrdinal486
#endif
#ifndef StormSMemHeapDestroyRaw
#define StormSMemHeapDestroyRaw StormOrdinal487
#endif
#ifndef StormSMemHeapFreeRaw
#define StormSMemHeapFreeRaw StormOrdinal488
#endif
#ifndef StormSMemHeapReAllocRaw
#define StormSMemHeapReAllocRaw StormOrdinal489
#endif
#ifndef StormSMemHeapSizeRaw
#define StormSMemHeapSizeRaw StormOrdinal490_ThisCall
#endif
#ifndef StormSMemCopyRaw
#define StormSMemCopyRaw StormOrdinal491
#endif
#ifndef StormSMemFillRaw
#define StormSMemFillRaw StormOrdinal492
#endif
#ifndef StormSMemMoveRaw
#define StormSMemMoveRaw StormOrdinal493
#endif
#ifndef StormSMemZeroRaw
#define StormSMemZeroRaw StormOrdinal494
#endif
#ifndef StormSMemCmpRaw
#define StormSMemCmpRaw StormOrdinal495
#endif
#ifndef StormSMemSetDebugFlagsRaw
#define StormSMemSetDebugFlagsRaw StormOrdinal496
#endif
#ifndef StormSMemDumpStateRaw
#define StormSMemDumpStateRaw StormOrdinal497
#endif
#ifndef StormSStrCopyRaw
#define StormSStrCopyRaw StormOrdinal501
#endif
#ifndef StormSStrHashRaw
#define StormSStrHashRaw StormOrdinal502
#endif
#ifndef StormSStrAppendRaw
#define StormSStrAppendRaw StormOrdinal503
#endif
#ifndef StormSStrTokenizeRaw
#define StormSStrTokenizeRaw StormOrdinal504
#endif
#ifndef StormSStrChrAnyDirectionRaw
#define StormSStrChrAnyDirectionRaw StormOrdinal505
#endif
#ifndef StormSStrLenRaw
#define StormSStrLenRaw StormOrdinal506
#endif
#ifndef StormSStrDupRaw
#define StormSStrDupRaw StormOrdinal507
#endif
#ifndef StormSStrCmpRaw
#define StormSStrCmpRaw StormOrdinal508
#endif
#ifndef StormSStrCmpIRaw
#define StormSStrCmpIRaw StormOrdinal509
#endif
#ifndef StormSMsgBreakHandlerChainRaw
#define StormSMsgBreakHandlerChainRaw StormOrdinal511
#endif
#ifndef StormSMsgUnregisterCommandRaw
#define StormSMsgUnregisterCommandRaw StormOrdinal512
#endif
#ifndef StormSMsgUnregisterKeyDownRaw
#define StormSMsgUnregisterKeyDownRaw StormOrdinal513
#endif
#ifndef StormSMsgUnregisterKeyUpRaw
#define StormSMsgUnregisterKeyUpRaw StormOrdinal514
#endif
#ifndef StormSMsgUnregisterMessageRaw
#define StormSMsgUnregisterMessageRaw StormOrdinal515
#endif
#ifndef StormSMsgGetDefWindowProcRaw
#define StormSMsgGetDefWindowProcRaw StormOrdinal516
#endif
#ifndef StormSDrawSetWindowRaw
#define StormSDrawSetWindowRaw StormOrdinal517
#endif
#ifndef StormSDrawGetWindowRaw
#define StormSDrawGetWindowRaw StormOrdinal518
#endif
#ifndef StormSRgnClearRaw
#define StormSRgnClearRaw StormOrdinal521
#endif
#ifndef StormSRgnCombineRectRaw
#define StormSRgnCombineRectRaw StormOrdinal523
#endif
#ifndef StormSRgnCreateRaw
#define StormSRgnCreateRaw StormOrdinal524
#endif
#ifndef StormSRgnDeleteRaw
#define StormSRgnDeleteRaw StormOrdinal525
#endif
#ifndef StormSRgnDuplicateRaw
#define StormSRgnDuplicateRaw StormOrdinal527
#endif
#ifndef StormSRgnGetRectParamsRaw
#define StormSRgnGetRectParamsRaw StormOrdinal528
#endif
#ifndef StormSRgnGetRectsRaw
#define StormSRgnGetRectsRaw StormOrdinal529
#endif
#ifndef StormSRgnGetBoundingRectRaw
#define StormSRgnGetBoundingRectRaw StormOrdinal530
#endif
#ifndef StormSRgnIsPointInRegionRaw
#define StormSRgnIsPointInRegionRaw StormOrdinal531
#endif
#ifndef StormSRgnIsRectInRegionRaw
#define StormSRgnIsRectInRegionRaw StormOrdinal532
#endif
#ifndef StormSRgnOffsetRaw
#define StormSRgnOffsetRaw StormOrdinal533
#endif
#ifndef StormSRgnCombineRectfRaw
#define StormSRgnCombineRectfRaw StormOrdinal534
#endif
#ifndef StormSRgnGetRectParamsfRaw
#define StormSRgnGetRectParamsfRaw StormOrdinal535
#endif
#ifndef StormSRgnGetRectsfRaw
#define StormSRgnGetRectsfRaw StormOrdinal536
#endif
#ifndef StormSRgnGetBoundingRectfRaw
#define StormSRgnGetBoundingRectfRaw StormOrdinal537
#endif
#ifndef StormSRgnIsPointInRegionfRaw
#define StormSRgnIsPointInRegionfRaw StormOrdinal538
#endif
#ifndef StormSRgnIsRectInRegionfRaw
#define StormSRgnIsRectInRegionfRaw StormOrdinal539
#endif
#ifndef StormSRgnOffsetfRaw
#define StormSRgnOffsetfRaw StormOrdinal540
#endif
#ifndef StormSLogCloseRaw
#define StormSLogCloseRaw StormOrdinal541
#endif
#ifndef StormSLogCreateRaw
#define StormSLogCreateRaw StormOrdinal542
#endif
#ifndef StormSLogSetTimeStampsRaw
#define StormSLogSetTimeStampsRaw StormOrdinal543
#endif
#ifndef StormSLogDumpRaw
#define StormSLogDumpRaw StormOrdinal544
#endif
#ifndef StormSLogFlushRaw
#define StormSLogFlushRaw StormOrdinal545
#endif
#ifndef StormSLogFlushAllRaw
#define StormSLogFlushAllRaw StormOrdinal546
#endif
#ifndef StormSLogPendRaw
#define StormSLogPendRaw StormOrdinal547
#endif
#ifndef StormSLogWriteRaw
#define StormSLogWriteRaw StormOrdinal548
#endif
#ifndef StormSLogSetIndentRaw
#define StormSLogSetIndentRaw StormOrdinal549
#endif
#ifndef StormSLogAddIndentRaw
#define StormSLogAddIndentRaw StormOrdinal550
#endif
#ifndef StormSCompCompressRaw
#define StormSCompCompressRaw StormOrdinal551
#endif
#ifndef StormSCompDecompressRaw
#define StormSCompDecompressRaw StormOrdinal552
#endif
#ifndef StormSErrFatalFmtRaw
#define StormSErrFatalFmtRaw StormOrdinal561
#endif
#ifndef StormSErrDisplayErrorFmtRaw
#define StormSErrDisplayErrorFmtRaw StormOrdinal562
#endif
#ifndef StormSErrIsDisplayingErrorRaw
#define StormSErrIsDisplayingErrorRaw StormOrdinal563
#endif
#ifndef StormSErrSetAssertLocationRaw
#define StormSErrSetAssertLocationRaw StormOrdinal564
#endif
#ifndef StormSStrChrRaw
#define StormSStrChrRaw StormOrdinal571
#endif
#ifndef StormSStrChrRRaw
#define StormSStrChrRRaw StormOrdinal572
#endif
#ifndef StormSStrToDoubleRaw
#define StormSStrToDoubleRaw StormOrdinal573
#endif
#ifndef StormSStrToDoubleCopyRaw
#define StormSStrToDoubleCopyRaw StormOrdinal574
#endif
#ifndef StormSStrToIntRaw
#define StormSStrToIntRaw StormOrdinal575
#endif
#ifndef StormSStrToUnsignedRaw
#define StormSStrToUnsignedRaw StormOrdinal576
#endif
#ifndef StormSStrToInt64Raw
#define StormSStrToInt64Raw StormOrdinal577
#endif
#ifndef StormSStrPrintfRaw
#define StormSStrPrintfRaw StormOrdinal578
#endif
#ifndef StormSBigAddRaw
#define StormSBigAddRaw StormOrdinal601
#endif
#ifndef StormSBigAndRaw
#define StormSBigAndRaw StormOrdinal602
#endif
#ifndef StormSBigCompareRaw
#define StormSBigCompareRaw StormOrdinal603
#endif
#ifndef StormSBigCopyRaw
#define StormSBigCopyRaw StormOrdinal604
#endif
#ifndef StormSBigDecRaw
#define StormSBigDecRaw StormOrdinal605
#endif
#ifndef StormSBigDelRaw
#define StormSBigDelRaw StormOrdinal606
#endif
#ifndef StormSBigDivRaw
#define StormSBigDivRaw StormOrdinal607
#endif
#ifndef StormSBigFindPrimeRaw
#define StormSBigFindPrimeRaw StormOrdinal608
#endif
#ifndef StormSBigFromBinaryRaw
#define StormSBigFromBinaryRaw StormOrdinal609
#endif
#ifndef StormSBigFromStrRaw
#define StormSBigFromStrRaw StormOrdinal610
#endif
#ifndef StormSBigFromStuffedRaw
#define StormSBigFromStuffedRaw StormOrdinal611
#endif
#ifndef StormSBigFromUnsignedRaw
#define StormSBigFromUnsignedRaw StormOrdinal612
#endif
#ifndef StormSBigGcdRaw
#define StormSBigGcdRaw StormOrdinal613
#endif
#ifndef StormSBigIncRaw
#define StormSBigIncRaw StormOrdinal614
#endif
#ifndef StormSBigInvModRaw
#define StormSBigInvModRaw StormOrdinal615
#endif
#ifndef StormSBigIsEvenRaw
#define StormSBigIsEvenRaw StormOrdinal616
#endif
#ifndef StormSBigIsOddRaw
#define StormSBigIsOddRaw StormOrdinal617
#endif
#ifndef StormSBigIsOneRaw
#define StormSBigIsOneRaw StormOrdinal618
#endif
#ifndef StormSBigIsPrimeRaw
#define StormSBigIsPrimeRaw StormOrdinal619
#endif
#ifndef StormSBigIsZeroRaw
#define StormSBigIsZeroRaw StormOrdinal620
#endif
#ifndef StormSBigModRaw
#define StormSBigModRaw StormOrdinal621
#endif
#ifndef StormSBigMulRaw
#define StormSBigMulRaw StormOrdinal622
#endif
#ifndef StormSBigMulModRaw
#define StormSBigMulModRaw StormOrdinal623
#endif
#ifndef StormSBigNewRaw
#define StormSBigNewRaw StormOrdinal624
#endif
#ifndef StormSBigNotRaw
#define StormSBigNotRaw StormOrdinal625
#endif
#ifndef StormSBigOrRaw
#define StormSBigOrRaw StormOrdinal626
#endif
#ifndef StormSBigPowRaw
#define StormSBigPowRaw StormOrdinal627
#endif
#ifndef StormSBigPowModRaw
#define StormSBigPowModRaw StormOrdinal628
#endif
#ifndef StormSBigRandRaw
#define StormSBigRandRaw StormOrdinal629
#endif
#ifndef StormSBigSetPowerOfTwoRaw
#define StormSBigSetPowerOfTwoRaw StormOrdinal630
#endif
#ifndef StormSBigSetOneRaw
#define StormSBigSetOneRaw StormOrdinal631
#endif
#ifndef StormSBigSetZeroRaw
#define StormSBigSetZeroRaw StormOrdinal632
#endif
#ifndef StormSBigShlRaw
#define StormSBigShlRaw StormOrdinal633
#endif
#ifndef StormSBigShrRaw
#define StormSBigShrRaw StormOrdinal634
#endif
#ifndef StormSBigSquareRaw
#define StormSBigSquareRaw StormOrdinal635
#endif
#ifndef StormSBigSubtractRaw
#define StormSBigSubtractRaw StormOrdinal636
#endif
#ifndef StormSBigToBinaryArrayRaw
#define StormSBigToBinaryArrayRaw StormOrdinal637
#endif
#ifndef StormSBigToBinaryBufferRaw
#define StormSBigToBinaryBufferRaw StormOrdinal638
#endif
#ifndef StormSBigToBinaryPtrRaw
#define StormSBigToBinaryPtrRaw StormOrdinal639
#endif
#ifndef StormSBigToStrArrayRaw
#define StormSBigToStrArrayRaw StormOrdinal640
#endif
#ifndef StormSBigToStrBufferRaw
#define StormSBigToStrBufferRaw StormOrdinal641
#endif
#ifndef StormSBigToStrPtrRaw
#define StormSBigToStrPtrRaw StormOrdinal642
#endif
#ifndef StormSBigToStuffedArrayRaw
#define StormSBigToStuffedArrayRaw StormOrdinal643
#endif
#ifndef StormSBigToStuffedBufferRaw
#define StormSBigToStuffedBufferRaw StormOrdinal644
#endif
#ifndef StormSBigToStuffedPtrRaw
#define StormSBigToStuffedPtrRaw StormOrdinal645
#endif
#ifndef StormSBigToUnsignedRaw
#define StormSBigToUnsignedRaw StormOrdinal646
#endif
#ifndef StormSBigXorRaw
#define StormSBigXorRaw StormOrdinal647
#endif

#endif
