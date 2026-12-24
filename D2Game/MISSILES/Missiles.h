#ifndef D2RE_D2GAME_MISSILES_H
#define D2RE_D2GAME_MISSILES_H

#include "../D2game.h"

UNIT *__fastcall MissilesCreate(GAME *ptGame, MISSILECREATE *ptCreate);
void __fastcall MissilesSendToClient(CLIENT *ptClient, GAME *ptGame, UNIT *hMissile, BOOL fTarget);

void __fastcall MissilesFreeAll(GAME *ptGame);
void __fastcall MissilesUnitInit(GAME *ptGame, UNIT *hUnit, DWORD dwUnitId);
void __fastcall MissilesUnitFree(GAME *ptGame, UNIT *hUnit);
#endif
