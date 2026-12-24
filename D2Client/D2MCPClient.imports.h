#ifndef MATCHC_D2MCPCLIENT_IMPORTS_H
#define MATCHC_D2MCPCLIENT_IMPORTS_H

#include <windows.h>

struct D2MCPCONNECT;
struct D2MCPGAMECREATE;
struct D2MCPGAMEQUERY;
struct D2MCPGAMEINFO;

typedef void(__fastcall *D2MCPNEWSCALLBACK)(DWORD, DWORD, BYTE *);
typedef void(__fastcall *D2MCPLADDERDONECALLBACK)(void);
typedef void(__fastcall *D2MCPLADDERCALLBACK)(int, int, int, BYTE, BYTE *);
typedef void(__fastcall *D2MCPWORDCALLBACK)(WORD, BYTE *);

HANDLE __stdcall D2MCPConnect(D2MCPCONNECT *);
void __cdecl D2MCPClose(void);
BOOL __cdecl D2MCPIsConnected(void);
BOOL __cdecl D2MCPPoll(void);
BOOL __fastcall ToMCPSendCreateGame(D2MCPGAMECREATE *, WORD);
BOOL __fastcall ToMCPSendJoinGame(const char *, const char *, WORD);
BOOL __fastcall ToMCPSendGameListQuery(D2MCPGAMEQUERY *, WORD);
BOOL __fastcall ToMCPSendGameDetailsQuery(const char *, WORD);
BOOL __stdcall ToMCPCreateCharacter(const char *, DWORD, DWORD);
BOOL __stdcall ToMCPSelectCharacter(const char *);
void __fastcall D2MCPSetCallbackSecond(D2MCPWORDCALLBACK);
void __fastcall D2MCPSetCallbackFirst(D2MCPWORDCALLBACK);
void __fastcall D2MCPSetLadderCallback(D2MCPLADDERCALLBACK, D2MCPLADDERDONECALLBACK);
BOOL __fastcall ToMCPSendTextAndWordFirst(const char *, WORD);
BOOL __fastcall ToMCPSendTextAndWordSecond(const char *, WORD);
char *__cdecl D2MCPGetGameAddress(void);
WORD __cdecl D2MCPGetReplyToken(void);
DWORD __cdecl D2MCPGetGameId(void);
DWORD __cdecl D2MCPGetGameToken(void);
D2MCPGAMEINFO *__cdecl D2MCPGetGameInfo(void);
void __cdecl D2MCPClearGameInfo(void);
BOOL __fastcall ToMCPSendDeleteCharacter(const char *, WORD);
BOOL __fastcall ToMCPSendTwoTexts(const char *, const char *);
BOOL __fastcall ToMCPSendText(const char *);
BOOL __cdecl ToMCPSendBareFirst(void);
BOOL __cdecl ToMCPSendBareSecond(void);
BOOL __cdecl ToMCPSendBareThird(void);
BOOL __fastcall ToMCPSendLadder(BYTE, WORD);
void __stdcall D2MCPSetCreateCharacterReply(BOOL);
BOOL __cdecl D2MCPGetCreateCharacterReply(void);
void __stdcall D2MCPSetSelectCharacterReply(BOOL);
BOOL __cdecl D2MCPGetSelectCharacterReply(void);
void __stdcall D2MCPSetDeleteCharacterReply(BOOL);
BOOL __cdecl D2MCPGetDeleteCharacterReply(void);
void __stdcall D2MCPSetStatusReplyFirst(BOOL);
BOOL __cdecl D2MCPGetStatusReplyFirst(void);
void __stdcall D2MCPSetStatusReplySecond(BOOL);
BOOL __cdecl D2MCPGetStatusReplySecond(void);
DWORD __stdcall D2MCPGetTextPair(char *, char *);
void __stdcall D2MCPSetTextPair(DWORD, const char *, const char *);
BOOL __cdecl D2MCPGetStatusReplyThird(void);
void __stdcall D2MCPSetStatusReplyThird(BOOL);
BOOL __cdecl D2MCPGetStatusReplyFourth(void);
void __stdcall D2MCPSetStatusReplyFourth(BOOL);
BOOL __cdecl D2MCPGetAddressReply(void);
void __stdcall D2MCPSetAddressReply(BOOL);
DWORD __cdecl D2MCPGetStatus(void);
void __stdcall D2MCPSetStatus(DWORD);
void __fastcall D2MCPSetNewsCallback(D2MCPNEWSCALLBACK);
BOOL __cdecl ToMCPSendNewsRequest(void);

#endif
