#ifndef MATCHC_D2GAME_IMPORTS_H
#define MATCHC_D2GAME_IMPORTS_H

#include <windows.h>

struct GAMEINFO;
struct GAMEUNITINFO;
struct GAMEUNITCLASS;
struct GAMECENSUS;
struct EVENTCALLBACKTABLE;
struct GAME;
struct TASK;

DWORD __cdecl ArenaGetUnwrittenValue(void);
DWORD __stdcall GameProcessMessages(void);
DWORD __stdcall GameUpdateAll(BOOL);
DWORD __stdcall GameSendAll(BOOL, BOOL);
void __cdecl GameCloseAll(void);
DWORD __stdcall GameReceiveData(DWORD, BYTE *, WORD, WORD, DWORD, DWORD, DWORD *);
int __stdcall GameSetFps(int);
DWORD __stdcall GameSetStartAct(DWORD);
DWORD __stdcall GameSetSeed(DWORD);
DWORD __cdecl GameGetFirstSeed(void);
int __cdecl GameGetCount(void);
int __stdcall GameGetNumClients(WORD);
BOOL __stdcall GameGetInfo(WORD, GAMEINFO *);
int __stdcall GameGetIds(WORD *, int);
int __stdcall GameCountPlayers(WORD);
int __stdcall GameGetPlayerInfo(WORD, GAMEUNITINFO *, int);
int __stdcall GameGetUnitInfo(WORD, int, GAMEUNITINFO *, DWORD *, DWORD *);
void __stdcall GameCountUnitClasses(WORD, GAMEUNITCLASS *, int);
void __stdcall GameCountAllUnits(GAMECENSUS *);
void __stdcall GameBroadcast(BOOL, DWORD, char *);
void __stdcall GameSendText(WORD, char *);
void __stdcall GameSetEventCallbacks(EVENTCALLBACKTABLE *);
void __stdcall GameKickClient(DWORD);
UNIT *__stdcall DebugFindUnit(DWORD, DWORD);
struct ACT *__stdcall DebugGetAct(int);
int __cdecl DebugCountMonsters(void);
GAMEROOM *__stdcall DebugFindRoom(BYTE, int, int);
void __stdcall PlrSaveCharacterStd(GAME *, UNIT *, const char *);
BOOL __stdcall SUnitDmgRollRange(UNIT *, int *, int *);
void __cdecl DebugQuestsClearGate(void);
void __fastcall PlrMsgSetSaveEnabled(DWORD);
DWORD __stdcall QuestsGetPickedSet(GAME *);
BOOL __stdcall QuestsTestQuest(GAME *, int);
void __cdecl TaskInitTimer(void);
void __cdecl TaskFreeQueues(void);
int __cdecl TaskCreateQueue(void);
int __fastcall TaskGetDue(DWORD, TASK **);
int __fastcall TaskGetWait(DWORD);
void __fastcall TaskProcessGame(DWORD, TASK *);
BOOL __cdecl GameServerInit(void);
BOOL __stdcall GuildsReceiveSave(WORD, DWORD, WORD, WORD, WORD, const BYTE *);
BOOL __stdcall GuildsReceiveRoster(WORD, DWORD, WORD, WORD, WORD, const BYTE *);
BOOL __cdecl GameListFree(void);
void __fastcall PlayerSetPlayersOverride(int);

extern "C"
{
	void __stdcall D2gameOrdinal10002(DWORD, DWORD);
	DWORD __cdecl D2gameOrdinal10051(...);
}

#endif
