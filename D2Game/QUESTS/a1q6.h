#ifndef D2RE_D2GAME_A1Q6_H
#define D2RE_D2GAME_A1Q6_H

#include "../D2game.h"

void __fastcall A1Q6Init(QUEST *pQuest);
void __fastcall A1Q6NaviInit(QUEST *pQuest);

void __fastcall A1Q6PartyJoined(GAME *ptGame, UNIT *hUnit, void *pArg);

#endif
