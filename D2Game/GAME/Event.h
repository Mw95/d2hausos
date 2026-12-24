#ifndef D2RE_D2GAME_EVENT_H
#define D2RE_D2GAME_EVENT_H

#include "../D2game.h"

struct EVENT;

typedef BOOL (__fastcall *PFNUNITEVENT)(GAME *ptGame, UNIT *hUnit, BYTE eEventType, DWORD dwArg1, DWORD dwArg2);

void __fastcall EventRemoveByType(GAME *ptGame, UNIT *hUnit, int eEventType, DWORD dwArg);
void __fastcall EventRemoveByFunction(GAME *ptGame, UNIT *hUnit, int eEventType, PFNUNITEVENT pfnEvent);
void __fastcall EventAdd(GAME *ptGame, UNIT *hUnit, int eEventType, int nEventFrame, DWORD dwArg1, DWORD dwArg2);
void __fastcall EventAddPersistent(GAME *ptGame, UNIT *hUnit, int eEventType, DWORD dwArg1, DWORD dwArg2);
void __fastcall EventAddFunction(GAME *ptGame, UNIT *hUnit, int eEventType, int nEventFrame, PFNUNITEVENT pfnEvent, DWORD dwArg1, DWORD dwArg2);
void __fastcall EventUnitInit(GAME *ptGame, UNIT *hUnit);
void __fastcall EventUnitFree(GAME *ptGame, UNIT *hUnit);
void __fastcall EventListCreate(GAME *ptGame);
void __fastcall EventListFree(GAME *ptGame);
void __fastcall EventListRun(GAME *ptGame);
int __fastcall EventGetFirstFrame(GAME *ptGame, UNIT *hUnit, int eEventType);

#endif
