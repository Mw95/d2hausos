#ifndef D2GAME_H
#define D2GAME_H

#include <windows.h>

struct ACT;
struct EVENTCALLBACKTABLE;
struct GAME;
struct GAMECENSUS;
struct GAMEINFO;
struct GAMEROOM;
struct GAMEUNITCLASS;
struct GAMEUNITINFO;
struct TASK;
struct UNIT;

DWORD __cdecl ArenaGetUnwrittenValue(void);
void __stdcall GameSetDataTable(void *ptGameDataTbl, void *phGameList);
void __stdcall GameProcessMessages(void);
DWORD __stdcall GameUpdateAll(BOOL bLimit);
DWORD __stdcall GameSendAll(BOOL fUpdated, BOOL fFinal);
void __cdecl GameCloseAll(void);
DWORD __stdcall GameReceiveData(DWORD dwClientId, BYTE *pbData, WORD wLength, WORD wTotal, DWORD dwResult, DWORD dwUnused6, DWORD *pdwField158, DWORD dwTokenResult);
int __stdcall GameSetFps(int nFps);
DWORD __stdcall GameSetStartAct(DWORD dwAct);
DWORD __stdcall GameSetSeed(DWORD dwSeed);
DWORD __cdecl GameGetFirstSeed(void);
int __cdecl GameGetCount(void);
int __stdcall GameGetNumClients(WORD wGameId);
BOOL __stdcall GameGetInfo(WORD wGameId, GAMEINFO *ptInfo);
int __stdcall GameGetIds(WORD *pwIds, int nMax);
int __stdcall GameCountPlayers(WORD wGameId);
int __stdcall GameGetPlayerInfo(WORD wGameId, GAMEUNITINFO *ptInfo, int nMax);
int __stdcall GameGetUnitInfo(WORD wGameId, int nCount, GAMEUNITINFO *ptInfo, DWORD *peTOUs, DWORD *pdwIds);
void __stdcall GameCountUnitClasses(WORD wGameId, GAMEUNITCLASS *ptHead, int eType);
void __stdcall GameCountAllUnits(GAMECENSUS *ptCensus);
void __stdcall GameBroadcast(BOOL bEvent, DWORD dwArg, char *szText);
void __stdcall GameSendText(WORD wGameId, char *szText);
void __stdcall GameSetEventCallbacks(EVENTCALLBACKTABLE *ptTable);
void __stdcall GameKickClient(DWORD dwClientId);
UNIT * __stdcall DebugFindUnit(DWORD eType, DWORD dwId);
ACT * __stdcall DebugGetAct(int nAct);
int __cdecl DebugCountMonsters(void);
GAMEROOM * __stdcall DebugFindRoom(BYTE bAct, int nX, int nY);
void __stdcall PlrSaveCharacterStd(GAME *ptGame, UNIT *hUnit, const char *pszName);
BOOL __stdcall SUnitDmgRollRange(UNIT *hUnit, int *pnFirst, int *pnSecond);
void __fastcall GuildsSpawnRankObject(GAME *ptGame, int nLevelId, BYTE bRank);
void __cdecl DebugQuestsClearGate(void);
void __fastcall PlrMsgSetSaveEnabled(DWORD dwEnabled);
DWORD __stdcall QuestsGetPickedSet(GAME *ptGame);
BOOL __stdcall QuestsTestQuest(GAME *ptGame, int nQuest);
void __cdecl TaskInitTimer(void);
void __cdecl TaskFreeQueues(void);
int __cdecl TaskCreateQueue(void);
BOOL __fastcall TaskQueueGame(TASK *ptTask, DWORD eType, DWORD dwGameId);
int __fastcall TaskGetDue(DWORD nQueueRaw, TASK **pptTask);
int __fastcall TaskGetWait(DWORD nQueueRaw);
void __fastcall TaskProcessGame(DWORD nQueue, TASK *ptTask);
BOOL __cdecl GameServerInit(void);
BOOL __stdcall GameCreate(char *szGameName, char *szField36, char *szField46, DWORD dwFlags, BYTE bField47, BYTE bField48, BYTE bField4a, WORD *pwGameId);
BOOL __stdcall GuildsReceiveSave(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);
BOOL __stdcall GuildsReceiveRoster(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);
BOOL __cdecl GameListFree(void);
DWORD __cdecl GameGetFps(void);
void __stdcall GameGetMemoryInfo(DWORD *pdwPoolSize, DWORD *pdwMaxPoolSize);
void __stdcall GameGetClientCounts(WORD *pwCounts, int nMax);
void __stdcall GameGetAgeCounts(WORD *pwCounts, int nMax);
BOOL __stdcall GameDisconnectByName(const char *szName, DWORD bReason);
void __stdcall GameSetExportValue(DWORD dwValue);
int __stdcall GameGetExpansionCount(void);
int __stdcall GameGetExpansionClientCount(void);
void __fastcall PlayerSetPlayersOverride(int nPlayers);
void __stdcall GameExportEmpty1(void);
void __stdcall GameExportEmpty2(void);
DWORD __stdcall GameExportEcho(DWORD dwValue);

#endif
