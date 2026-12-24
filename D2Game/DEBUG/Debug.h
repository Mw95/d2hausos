#ifndef D2RE_D2GAME_DEBUG_H
#define D2RE_D2GAME_DEBUG_H

#include "../D2game.h"

UNIT *__stdcall DebugFindUnit(DWORD eType, DWORD dwId);
struct ACT *__stdcall DebugGetAct(int nAct);
int __cdecl DebugCountMonsters(void);
GAMEROOM *__stdcall DebugFindRoom(BYTE bAct, int nX, int nY);
void __fastcall DebugUnitValue(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nValue, DWORD dwArg);
void __fastcall DebugHitRoll(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nChance, int nRoll);

void __fastcall DebugRoll(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nChance, int nRoll, const char *pszName);
void __fastcall DebugResist(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nOld, int nResist, int nReduce, int nNew, const char *pszName, DWORD dwArg);
#endif
