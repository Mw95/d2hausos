#ifndef D2RE_D2GAME_A2Q2_H
#define D2RE_D2GAME_A2Q2_H

#include "../D2game.h"

void __fastcall A2Q2Init(QUEST *pQuest);

void __fastcall A2Q4StaffMade(GAME *ptGame, UNIT *hUnit);
BYTE __fastcall A2Q2StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
#endif
