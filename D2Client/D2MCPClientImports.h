#ifndef MATCHC_D2MCPCLIENT_IMPORTS_WRAPPERS_H
#define MATCHC_D2MCPCLIENT_IMPORTS_WRAPPERS_H

#include "D2MCPClient.imports.h"

#ifndef D2MCPClientD2MCPConnect
#define D2MCPClientD2MCPConnect(ptConnect) \
	((HANDLE)D2MCPClientOrdinal10000((DWORD)(ptConnect)))
#endif

#ifndef D2MCPClientD2MCPClose
#define D2MCPClientD2MCPClose() \
	D2MCPClientOrdinal10001()
#endif

#ifndef D2MCPClientD2MCPIsConnected
#define D2MCPClientD2MCPIsConnected() \
	((BOOL)D2MCPClientOrdinal10002())
#endif

#ifndef D2MCPClientD2MCPPoll
#define D2MCPClientD2MCPPoll() \
	((BOOL)D2MCPClientOrdinal10003())
#endif

#ifndef D2MCPClientToMCPSendCreateGame
#define D2MCPClientToMCPSendCreateGame(ptGame, wToken) \
	((BOOL)D2MCPClientOrdinal10004((DWORD)(ptGame), (DWORD)(wToken)))
#endif

#ifndef D2MCPClientToMCPSendJoinGame
#define D2MCPClientToMCPSendJoinGame(pszText1, pszText2, wToken) \
	((BOOL)D2MCPClientOrdinal10005((DWORD)(pszText1), (DWORD)(pszText2), (DWORD)(wToken)))
#endif

#ifndef D2MCPClientToMCPSendGameListQuery
#define D2MCPClientToMCPSendGameListQuery(ptQuery, wToken) \
	((BOOL)D2MCPClientOrdinal10006((DWORD)(ptQuery), (DWORD)(wToken)))
#endif

#ifndef D2MCPClientToMCPSendGameDetailsQuery
#define D2MCPClientToMCPSendGameDetailsQuery(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10007((DWORD)(pszText), (DWORD)(wToken)))
#endif

#ifndef D2MCPClientToMCPCreateCharacter
#define D2MCPClientToMCPCreateCharacter(pszName, dwClass, dwFlags) \
	((BOOL)D2MCPClientOrdinal10008((DWORD)(pszName), (DWORD)(dwClass), (DWORD)(dwFlags)))
#endif

#ifndef D2MCPClientToMCPSelectCharacter
#define D2MCPClientToMCPSelectCharacter(pszName) \
	((BOOL)D2MCPClientOrdinal10009((DWORD)(pszName)))
#endif

#ifndef D2MCPClientD2MCPSetCallbackSecond
#define D2MCPClientD2MCPSetCallbackSecond(pfn) \
	D2MCPClientOrdinal10010((DWORD)(pfn))
#endif

#ifndef D2MCPClientD2MCPSetCallbackFirst
#define D2MCPClientD2MCPSetCallbackFirst(pfn) \
	D2MCPClientOrdinal10011((DWORD)(pfn))
#endif

#ifndef D2MCPClientD2MCPSetLadderCallback
#define D2MCPClientD2MCPSetLadderCallback(pfn) \
	D2MCPClientOrdinal10012((DWORD)(pfn))
#endif

#ifndef D2MCPClientToMCPSendTextAndWordFirst
#define D2MCPClientToMCPSendTextAndWordFirst(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10013((DWORD)(pszText), (DWORD)(wToken)))
#endif

#ifndef D2MCPClientToMCPSendTextAndWordSecond
#define D2MCPClientToMCPSendTextAndWordSecond(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10014((DWORD)(pszText), (DWORD)(wToken)))
#endif

#ifndef D2MCPClientD2MCPGetGameAddress
#define D2MCPClientD2MCPGetGameAddress() \
	((char *)D2MCPClientOrdinal10015())
#endif

#ifndef D2MCPClientD2MCPGetReplyToken
#define D2MCPClientD2MCPGetReplyToken() \
	((WORD)D2MCPClientOrdinal10016())
#endif

#ifndef D2MCPClientD2MCPGetGameId
#define D2MCPClientD2MCPGetGameId() \
	D2MCPClientOrdinal10017()
#endif

#ifndef D2MCPClientD2MCPGetGameToken
#define D2MCPClientD2MCPGetGameToken() \
	D2MCPClientOrdinal10018()
#endif

#ifndef D2MCPClientD2MCPGetGameInfo
#define D2MCPClientD2MCPGetGameInfo() \
	((void *)D2MCPClientOrdinal10019())
#endif

#ifndef D2MCPClientD2MCPClearGameInfo
#define D2MCPClientD2MCPClearGameInfo() \
	D2MCPClientOrdinal10020()
#endif

#ifndef D2MCPClientToMCPSendDeleteCharacter
#define D2MCPClientToMCPSendDeleteCharacter(wToken) \
	((BOOL)D2MCPClientOrdinal10021((DWORD)(wToken)))
#endif

#ifndef D2MCPClientToMCPSendTwoTexts
#define D2MCPClientToMCPSendTwoTexts(pszText1, pszText2) \
	((BOOL)D2MCPClientOrdinal10022((DWORD)(pszText1), (DWORD)(pszText2)))
#endif

#ifndef D2MCPClientToMCPSendText
#define D2MCPClientToMCPSendText(pszText) \
	((BOOL)D2MCPClientOrdinal10023((DWORD)(pszText)))
#endif

#ifndef D2MCPClientToMCPSendBareFirst
#define D2MCPClientToMCPSendBareFirst() \
	((BOOL)((DWORD (__cdecl *)(void))D2MCPClientOrdinal10024)())
#endif

#ifndef D2MCPClientToMCPSendBareSecond
#define D2MCPClientToMCPSendBareSecond() \
	((BOOL)((DWORD (__cdecl *)(void))D2MCPClientOrdinal10025)())
#endif

#ifndef D2MCPClientToMCPSendBareThird
#define D2MCPClientToMCPSendBareThird() \
	((BOOL)((DWORD (__cdecl *)(void))D2MCPClientOrdinal10026)())
#endif

#ifndef D2MCPClientToMCPSendLadder
#define D2MCPClientToMCPSendLadder(bValue) \
	((BOOL)D2MCPClientOrdinal10027((DWORD)(bValue)))
#endif

#ifndef D2MCPClientD2MCPSetCreateCharacterReply
#define D2MCPClientD2MCPSetCreateCharacterReply(f) \
	D2MCPClientOrdinal10028((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetCreateCharacterReply
#define D2MCPClientD2MCPGetCreateCharacterReply() \
	((BOOL)D2MCPClientOrdinal10029())
#endif

#ifndef D2MCPClientD2MCPSetSelectCharacterReply
#define D2MCPClientD2MCPSetSelectCharacterReply(f) \
	D2MCPClientOrdinal10030((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetSelectCharacterReply
#define D2MCPClientD2MCPGetSelectCharacterReply() \
	((BOOL)D2MCPClientOrdinal10031())
#endif

#ifndef D2MCPClientD2MCPSetDeleteCharacterReply
#define D2MCPClientD2MCPSetDeleteCharacterReply(f) \
	D2MCPClientOrdinal10032((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetDeleteCharacterReply
#define D2MCPClientD2MCPGetDeleteCharacterReply() \
	((BOOL)D2MCPClientOrdinal10033())
#endif

#ifndef D2MCPClientD2MCPSetStatusReplyFirst
#define D2MCPClientD2MCPSetStatusReplyFirst(f) \
	D2MCPClientOrdinal10034((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetStatusReplyFirst
#define D2MCPClientD2MCPGetStatusReplyFirst() \
	((BOOL)D2MCPClientOrdinal10035())
#endif

#ifndef D2MCPClientD2MCPSetStatusReplySecond
#define D2MCPClientD2MCPSetStatusReplySecond(f) \
	D2MCPClientOrdinal10036((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetStatusReplySecond
#define D2MCPClientD2MCPGetStatusReplySecond() \
	((BOOL)D2MCPClientOrdinal10037())
#endif

#ifndef D2MCPClientD2MCPGetTextPair
#define D2MCPClientD2MCPGetTextPair(pszText1, pszText2) \
	D2MCPClientOrdinal10038((DWORD)(pszText1), (DWORD)(pszText2))
#endif

#ifndef D2MCPClientD2MCPSetTextPair
#define D2MCPClientD2MCPSetTextPair(dwValue, pszText1, pszText2) \
	D2MCPClientOrdinal10039((DWORD)(dwValue), (DWORD)(pszText1), (DWORD)(pszText2))
#endif

#ifndef D2MCPClientD2MCPGetStatusReplyThird
#define D2MCPClientD2MCPGetStatusReplyThird() \
	((BOOL)D2MCPClientOrdinal10040())
#endif

#ifndef D2MCPClientD2MCPSetStatusReplyThird
#define D2MCPClientD2MCPSetStatusReplyThird(f) \
	D2MCPClientOrdinal10041((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetStatusReplyFourth
#define D2MCPClientD2MCPGetStatusReplyFourth() \
	((BOOL)D2MCPClientOrdinal10042())
#endif

#ifndef D2MCPClientD2MCPSetStatusReplyFourth
#define D2MCPClientD2MCPSetStatusReplyFourth(f) \
	D2MCPClientOrdinal10043((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetAddressReply
#define D2MCPClientD2MCPGetAddressReply() \
	((BOOL)D2MCPClientOrdinal10044())
#endif

#ifndef D2MCPClientD2MCPSetAddressReply
#define D2MCPClientD2MCPSetAddressReply(f) \
	D2MCPClientOrdinal10045((DWORD)(f))
#endif

#ifndef D2MCPClientD2MCPGetStatus
#define D2MCPClientD2MCPGetStatus() \
	D2MCPClientOrdinal10046()
#endif

#ifndef D2MCPClientD2MCPSetStatus
#define D2MCPClientD2MCPSetStatus(dwStatus) \
	D2MCPClientOrdinal10047((DWORD)(dwStatus))
#endif

#ifndef D2MCPClientD2MCPSetNewsCallback
#define D2MCPClientD2MCPSetNewsCallback(pfn) \
	D2MCPClientOrdinal10048((DWORD)(pfn))
#endif

#ifndef D2MCPClientToMCPSendNewsRequest
#define D2MCPClientToMCPSendNewsRequest() \
	((BOOL)((DWORD (__cdecl *)(void))D2MCPClientOrdinal10049)())
#endif

#ifndef D2MCPClientD2MCPConnectRaw
#define D2MCPClientD2MCPConnectRaw D2MCPClientOrdinal10000
#endif
#ifndef D2MCPClientD2MCPCloseRaw
#define D2MCPClientD2MCPCloseRaw D2MCPClientOrdinal10001
#endif
#ifndef D2MCPClientD2MCPIsConnectedRaw
#define D2MCPClientD2MCPIsConnectedRaw D2MCPClientOrdinal10002
#endif
#ifndef D2MCPClientD2MCPPollRaw
#define D2MCPClientD2MCPPollRaw D2MCPClientOrdinal10003
#endif
#ifndef D2MCPClientToMCPSendCreateGameRaw
#define D2MCPClientToMCPSendCreateGameRaw D2MCPClientOrdinal10004
#endif
#ifndef D2MCPClientToMCPSendJoinGameRaw
#define D2MCPClientToMCPSendJoinGameRaw D2MCPClientOrdinal10005
#endif
#ifndef D2MCPClientToMCPSendGameListQueryRaw
#define D2MCPClientToMCPSendGameListQueryRaw D2MCPClientOrdinal10006
#endif
#ifndef D2MCPClientToMCPSendGameDetailsQueryRaw
#define D2MCPClientToMCPSendGameDetailsQueryRaw D2MCPClientOrdinal10007
#endif
#ifndef D2MCPClientToMCPCreateCharacterRaw
#define D2MCPClientToMCPCreateCharacterRaw D2MCPClientOrdinal10008
#endif
#ifndef D2MCPClientToMCPSelectCharacterRaw
#define D2MCPClientToMCPSelectCharacterRaw D2MCPClientOrdinal10009
#endif
#ifndef D2MCPClientD2MCPSetCallbackSecondRaw
#define D2MCPClientD2MCPSetCallbackSecondRaw D2MCPClientOrdinal10010
#endif
#ifndef D2MCPClientD2MCPSetCallbackFirstRaw
#define D2MCPClientD2MCPSetCallbackFirstRaw D2MCPClientOrdinal10011
#endif
#ifndef D2MCPClientD2MCPSetLadderCallbackRaw
#define D2MCPClientD2MCPSetLadderCallbackRaw D2MCPClientOrdinal10012
#endif
#ifndef D2MCPClientToMCPSendTextAndWordFirstRaw
#define D2MCPClientToMCPSendTextAndWordFirstRaw D2MCPClientOrdinal10013
#endif
#ifndef D2MCPClientToMCPSendTextAndWordSecondRaw
#define D2MCPClientToMCPSendTextAndWordSecondRaw D2MCPClientOrdinal10014
#endif
#ifndef D2MCPClientD2MCPGetGameAddressRaw
#define D2MCPClientD2MCPGetGameAddressRaw D2MCPClientOrdinal10015
#endif
#ifndef D2MCPClientD2MCPGetReplyTokenRaw
#define D2MCPClientD2MCPGetReplyTokenRaw D2MCPClientOrdinal10016
#endif
#ifndef D2MCPClientD2MCPGetGameIdRaw
#define D2MCPClientD2MCPGetGameIdRaw D2MCPClientOrdinal10017
#endif
#ifndef D2MCPClientD2MCPGetGameTokenRaw
#define D2MCPClientD2MCPGetGameTokenRaw D2MCPClientOrdinal10018
#endif
#ifndef D2MCPClientD2MCPGetGameInfoRaw
#define D2MCPClientD2MCPGetGameInfoRaw D2MCPClientOrdinal10019
#endif
#ifndef D2MCPClientD2MCPClearGameInfoRaw
#define D2MCPClientD2MCPClearGameInfoRaw D2MCPClientOrdinal10020
#endif
#ifndef D2MCPClientToMCPSendDeleteCharacterRaw
#define D2MCPClientToMCPSendDeleteCharacterRaw D2MCPClientOrdinal10021
#endif
#ifndef D2MCPClientToMCPSendTwoTextsRaw
#define D2MCPClientToMCPSendTwoTextsRaw D2MCPClientOrdinal10022
#endif
#ifndef D2MCPClientToMCPSendTextRaw
#define D2MCPClientToMCPSendTextRaw D2MCPClientOrdinal10023
#endif
#ifndef D2MCPClientToMCPSendBareFirstRaw
#define D2MCPClientToMCPSendBareFirstRaw D2MCPClientOrdinal10024
#endif
#ifndef D2MCPClientToMCPSendBareSecondRaw
#define D2MCPClientToMCPSendBareSecondRaw D2MCPClientOrdinal10025
#endif
#ifndef D2MCPClientToMCPSendBareThirdRaw
#define D2MCPClientToMCPSendBareThirdRaw D2MCPClientOrdinal10026
#endif
#ifndef D2MCPClientToMCPSendLadderRaw
#define D2MCPClientToMCPSendLadderRaw D2MCPClientOrdinal10027
#endif
#ifndef D2MCPClientD2MCPSetCreateCharacterReplyRaw
#define D2MCPClientD2MCPSetCreateCharacterReplyRaw D2MCPClientOrdinal10028
#endif
#ifndef D2MCPClientD2MCPGetCreateCharacterReplyRaw
#define D2MCPClientD2MCPGetCreateCharacterReplyRaw D2MCPClientOrdinal10029
#endif
#ifndef D2MCPClientD2MCPSetSelectCharacterReplyRaw
#define D2MCPClientD2MCPSetSelectCharacterReplyRaw D2MCPClientOrdinal10030
#endif
#ifndef D2MCPClientD2MCPGetSelectCharacterReplyRaw
#define D2MCPClientD2MCPGetSelectCharacterReplyRaw D2MCPClientOrdinal10031
#endif
#ifndef D2MCPClientD2MCPSetDeleteCharacterReplyRaw
#define D2MCPClientD2MCPSetDeleteCharacterReplyRaw D2MCPClientOrdinal10032
#endif
#ifndef D2MCPClientD2MCPGetDeleteCharacterReplyRaw
#define D2MCPClientD2MCPGetDeleteCharacterReplyRaw D2MCPClientOrdinal10033
#endif
#ifndef D2MCPClientD2MCPSetStatusReplyFirstRaw
#define D2MCPClientD2MCPSetStatusReplyFirstRaw D2MCPClientOrdinal10034
#endif
#ifndef D2MCPClientD2MCPGetStatusReplyFirstRaw
#define D2MCPClientD2MCPGetStatusReplyFirstRaw D2MCPClientOrdinal10035
#endif
#ifndef D2MCPClientD2MCPSetStatusReplySecondRaw
#define D2MCPClientD2MCPSetStatusReplySecondRaw D2MCPClientOrdinal10036
#endif
#ifndef D2MCPClientD2MCPGetStatusReplySecondRaw
#define D2MCPClientD2MCPGetStatusReplySecondRaw D2MCPClientOrdinal10037
#endif
#ifndef D2MCPClientD2MCPGetTextPairRaw
#define D2MCPClientD2MCPGetTextPairRaw D2MCPClientOrdinal10038
#endif
#ifndef D2MCPClientD2MCPSetTextPairRaw
#define D2MCPClientD2MCPSetTextPairRaw D2MCPClientOrdinal10039
#endif
#ifndef D2MCPClientD2MCPGetStatusReplyThirdRaw
#define D2MCPClientD2MCPGetStatusReplyThirdRaw D2MCPClientOrdinal10040
#endif
#ifndef D2MCPClientD2MCPSetStatusReplyThirdRaw
#define D2MCPClientD2MCPSetStatusReplyThirdRaw D2MCPClientOrdinal10041
#endif
#ifndef D2MCPClientD2MCPGetStatusReplyFourthRaw
#define D2MCPClientD2MCPGetStatusReplyFourthRaw D2MCPClientOrdinal10042
#endif
#ifndef D2MCPClientD2MCPSetStatusReplyFourthRaw
#define D2MCPClientD2MCPSetStatusReplyFourthRaw D2MCPClientOrdinal10043
#endif
#ifndef D2MCPClientD2MCPGetAddressReplyRaw
#define D2MCPClientD2MCPGetAddressReplyRaw D2MCPClientOrdinal10044
#endif
#ifndef D2MCPClientD2MCPSetAddressReplyRaw
#define D2MCPClientD2MCPSetAddressReplyRaw D2MCPClientOrdinal10045
#endif
#ifndef D2MCPClientD2MCPGetStatusRaw
#define D2MCPClientD2MCPGetStatusRaw D2MCPClientOrdinal10046
#endif
#ifndef D2MCPClientD2MCPSetStatusRaw
#define D2MCPClientD2MCPSetStatusRaw D2MCPClientOrdinal10047
#endif
#ifndef D2MCPClientD2MCPSetNewsCallbackRaw
#define D2MCPClientD2MCPSetNewsCallbackRaw D2MCPClientOrdinal10048
#endif
#ifndef D2MCPClientToMCPSendNewsRequestRaw
#define D2MCPClientToMCPSendNewsRequestRaw D2MCPClientOrdinal10049
#endif

#endif
