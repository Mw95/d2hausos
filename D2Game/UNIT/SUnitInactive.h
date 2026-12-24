#ifndef D2RE_D2GAME_SUNITINACTIVE_H
#define D2RE_D2GAME_SUNITINACTIVE_H

#include "../D2game.h"

struct INACTIVENODE;
struct INACTIVEITEM;
struct INACTIVEMONSTER;

void __fastcall SUnitInactiveRestoreRoom(GAME *ptGame, GAMEROOM *hRoom);
void __fastcall SUnitInactiveFreeAll(GAME *ptGame);
void __fastcall SUnitInactiveRemoveUnit(GAME *ptGame, UNIT *hUnit);
void __fastcall SUnitInactiveRemoveExpired(GAME *ptGame, int nAct);
void __fastcall SUnitInactiveRemoveClass(GAME *ptGame, WORD wType, WORD wClassId, BYTE bAct);

UNIT *__fastcall SUnitInactiveRestoreItem(GAME *ptGame, GAMEROOM *hRoom, struct INACTIVEITEM *ptRecord);
BOOL __fastcall SUnitInactiveFindDeadMonster(GAME *ptGame, GAMEROOM *hRoomNear, int nGameX, int nGameY, DWORD dwClassId);

#endif
